"""Control a dcttech USBRelay2 via the native Windows HID feature API."""
import ctypes
from ctypes import wintypes as win
from contextlib import contextmanager
import time
import uuid

CHANNELS = {"K30": 1, "K15": 2}
VID_PID = "vid_16c0&pid_05df"
REPORT_SIZE = 9


def feature_command(channel, energized):
    """Report 0, single-relay command, channel number, then reserved bytes."""
    if channel not in CHANNELS.values():
        raise ValueError(f"Unknown relay channel {channel}")
    return bytes((0, 0xff if energized else 0xfd, channel, 0, 0, 0, 0, 0, 0))


class HidRelay:
    """Open and verify a single, explicitly selected device."""

    def __init__(self):
        if not hasattr(ctypes, "WinDLL"):
            raise OSError("USBRelay2 requires Windows HID")
        self.hid = ctypes.WinDLL("hid", use_last_error=True)
        self.cfg = ctypes.WinDLL("cfgmgr32")
        self.kernel = ctypes.WinDLL("kernel32", use_last_error=True)
        self.hid.HidD_GetHidGuid.argtypes = [ctypes.c_void_p]
        self.hid.HidD_GetHidGuid.restype = None
        for name in ("HidD_GetProductString", "HidD_GetManufacturerString",
                     "HidD_GetFeature", "HidD_SetFeature"):
            function = getattr(self.hid, name)
            function.argtypes = [win.HANDLE, ctypes.c_void_p, win.ULONG]
            function.restype = ctypes.c_ubyte
        self.cfg.CM_Get_Device_Interface_List_SizeW.argtypes = [
            ctypes.POINTER(win.ULONG), ctypes.c_void_p, win.LPCWSTR, win.ULONG]
        self.cfg.CM_Get_Device_Interface_ListW.argtypes = [
            ctypes.c_void_p, win.LPCWSTR, win.LPWSTR, win.ULONG, win.ULONG]
        self.kernel.CreateFileW.argtypes = [
            win.LPCWSTR, win.DWORD, win.DWORD, ctypes.c_void_p, win.DWORD, win.DWORD, win.HANDLE]
        self.kernel.CreateFileW.restype = win.HANDLE
        self.kernel.CloseHandle.argtypes = [win.HANDLE]
        self.kernel.CloseHandle.restype = win.BOOL

    def paths(self):
        """Enumerate present HID interfaces using the HID class GUID."""
        guid = ctypes.create_string_buffer(16)
        self.hid.HidD_GetHidGuid(guid)
        if uuid.UUID(bytes_le=guid.raw) != uuid.UUID("4d1e55b2-f16f-11cf-88cb-001111000030"):
            raise OSError("Unexpected HID class GUID")
        size = win.ULONG()
        for _ in range(3):
            result = self.cfg.CM_Get_Device_Interface_List_SizeW(ctypes.byref(size), guid, None, 0)
            if result:
                raise OSError(f"HID interface list size error {result:#x}")
            if size.value <= 1:
                return []
            buffer = ctypes.create_unicode_buffer(size.value)
            result = self.cfg.CM_Get_Device_Interface_ListW(guid, None, buffer, size.value, 0)
            if result == 0:
                return [p for p in buffer[:].split("\0") if VID_PID in p.lower()]
            if result != 0x1a:  # CR_BUFFER_SMALL if the device list changed.
                raise OSError(f"HID interface list error {result:#x}")
        raise OSError("HID interface list kept changing")

    @contextmanager
    def open(self, path):
        # Shared USB HID access. Do not retain handles between commands.
        handle = self.kernel.CreateFileW(path, 0xc0000000, 3, None, 3, 0, None)
        if handle == ctypes.c_void_p(-1).value:
            raise ctypes.WinError(ctypes.get_last_error())
        try:
            yield handle
        finally:
            self.kernel.CloseHandle(handle)

    def descriptor(self, function, handle):
        buffer = ctypes.create_unicode_buffer(128)
        if not getattr(self.hid, function)(handle, buffer, ctypes.sizeof(buffer)):
            raise ctypes.WinError(ctypes.get_last_error())
        return buffer.value

    def status(self, handle):
        report = (ctypes.c_ubyte * REPORT_SIZE)()
        if not self.hid.HidD_GetFeature(handle, report, REPORT_SIZE):
            raise ctypes.WinError(ctypes.get_last_error())
        serial = bytes(report[1:6]).decode("ascii").strip("\0 ")
        if not serial or not serial.isprintable():
            raise ValueError("Invalid USBRelay2 ID")
        return serial, {name: bool(report[8] & (1 << (channel-1)))
                        for name, channel in CHANNELS.items()}

    def inventory(self):
        """Identify exact two-relay products sharing the VID/PID."""
        boards = []
        for path in self.paths():
            with self.open(path) as handle:
                if (self.descriptor("HidD_GetProductString", handle) != "USBRelay2"
                        or self.descriptor("HidD_GetManufacturerString", handle) != "www.dcttech.com"):
                    continue
                serial, states = self.status(handle)
                boards.append((path, serial, states))
        return boards

    def set(self, path, serial, name, on):
        """Confirm the board ID before changing output and verify the feature readback."""
        with self.open(path) as handle:
            found, states = self.status(handle)
            if found != serial:
                raise OSError("USBRelay2 ID changed before actuation")
            if states[name] != on:
                command = feature_command(CHANNELS[name], on)
                report = (ctypes.c_ubyte * REPORT_SIZE).from_buffer_copy(command)
                if not self.hid.HidD_SetFeature(handle, report, REPORT_SIZE):
                    raise ctypes.WinError(ctypes.get_last_error())
            found, states = self.status(handle)
            if found != serial or states[name] != on:
                raise OSError(f"USBRelay2 {name} state was not confirmed")
            return states


class BenchPower:
    """Map normally open K30/K15 contacts to USBRelay2 channels 1 and 2."""

    def __init__(self, serial, device=None):
        self.device = device if device is not None else HidRelay()
        matches = [(path, states) for path, board_id, states in self.device.inventory()
                   if board_id == serial]
        if len(matches) != 1:
            raise ValueError(f"Expected one USBRelay2 with ID {serial!r}, found {len(matches)}")
        self.path, self.initial = matches[0]
        self.serial = serial

    def set(self, name, on, evidence):
        before = time.time()
        states = self.device.set(self.path, self.serial, name, on)
        evidence.setdefault("relay", []).append({
            "serial": self.serial, "supply": name, "channel": CHANNELS[name],
            "contact": "NO", "requested_on": on, "requested_at": before,
            "confirmed_at": time.time(), "relay_readback": states,
        })


def list_boards():
    """Inventory only. Readback describes relay output state."""
    for _, serial, states in HidRelay().inventory():
        print(f"{serial}: K30/R1 NO={'ON' if states['K30'] else 'OFF'}, "
              f"K15/R2 NO={'ON' if states['K15'] else 'OFF'}")
