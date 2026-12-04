
/**
 * - linker file for - stacks, heap, descriptors, data lwip core...
 *
 *  CORE_ID (i.e.: CORE_ID = CPU0; if stack should be executed on CPU0)
 *  can be used to map memory on dedicated core
 */


/* This is the stack size of the TcpIp Stack  */
TcpIpStackSize  = 1K;

/* This is the heap memory internally used to created socket, store packets, send packets */
TcpIpHeapMemory = 16K;

SECTIONS
{

    /*
    * allocate space for the TcpIp Heap -> PxRos Memory Class is used
    * in order to allocated memory dynamically during run-time
    * i.e.:
    *
    * - stack size for TcpIp Driver Task
    * - zero data/nonzero data for TcpIp Driver Task
    * - zero data/nonzero data for HalGeth module
    * - heap memory for LwIp
    * - GMAC descriptors
    *
    * Note: Start- and endaddress for MPU of tcpipTask is mark by following symbols
    *
    * TcpIpTaskMemStart: Start address of protection area (RW access)
    * TcpIpTaskMemEnd: End address of protection arad (RW access)
    *
    */
    CORE_SEC(.tcpip.bss) : FLAGS(aw)
    {
        . = ALIGN(8);

        TcpIpTaskMemStart = .;

        /* Stack */
        TcpMemBase = .;
        . += TcpIpStackSize ;
        TcpStack = . ;

        /* heap memory (memory class) used internally to allocated memory dynamically for communication */
        . = ALIGN(8);
        TcpIpHeapMemoryStart = .;
        . += TcpIpHeapMemory ;
        TcpIpHeapMemoryEnd = .;

        /* Task global data, descriptors and buffers */
        . = ALIGN(8);
        TcpIpDataStart = .;
        *(.bss.a4.drv.tcpip*)
        *(.bss.a2.drv.tcpip*)
        *(.bss.a1.drv.tcpip*)
        TcpIpDataEnd = .;

        /* Globals or HalGeth */
        . = ALIGN(8);
        TcpIpHalDataStart = .;
        *HalGeth.o(.bss*)
        TcpIpHalDataEnd = .;

        /* zero data NetSocket / TcpIpTask */
        LwipMemBase = .;
        *(.netsocket.bss*)
        *(.tcpiptask.bss*)
        LwipMemEnd = .;

    } > CORE_SYM(DATA)

    CORE_SEC(.tcpip.data) : FLAGS(aw)
    {
    } > CORE_SYM(DATA)

    /* clear-data LwIP Stack   */
    CORE_SEC(.lwip.bss)  : FLAGS(aw)
    {
        . = ALIGN(8);
        *dhcp.o(.bss.a4*)
        *dhcp.o(.bss.a2*)
        *dhcp.o(.bss.a1*)
        *dhcp.o(.bss*)
        *etharp.o(.bss.a4*)
        *etharp.o(.bss.a2*)
        *etharp.o(.bss.a1*)
        *etharp.o(.bss*)
        *icmp.o(.bss.a4*)
        *icmp.o(.bss.a2*)
        *icmp.o(.bss.a1*)
        *icmp.o(.bss*)
        *ip4.o(.bss.a4*)
        *ip4.o(.bss.a2*)
        *ip4.o(.bss.a1*)
        *ip4.o(.bss*)
        *ip.o(.bss.a4*)
        *ip.o(.bss.a2*)
        *ip.o(.bss.a1*)
        *ip.o(.bss*)
        *ip_frag.o(.bss.a4*)
        *ip_frag.o(.bss.a2*)
        *ip_frag.o(.bss.a1*)
        *ip_frag.o(.bss*)
        *ip4_frag.o(.bss.a4*)
        *ip4_frag.o(.bss.a2*)
        *ip4_frag.o(.bss.a1*)
        *ip4_frag.o(.bss*)
        *ip_addr.o(.bss.a4*)
        *ip_addr.o(.bss.a2*)
        *ip_addr.o(.bss.a1*)
        *ip_addr.o(.bss*)
        *pbuf.o(.bss.a4*)
        *pbuf.o(.bss.a2*)
        *pbuf.o(.bss.a1*)
        *pbuf.o(.bss*)
        *mem.o(.bss.a8*) /* module changed by TTControl */
        *mem.o(.bss.a4*)
        *mem.o(.bss.a2*)
        *mem.o(.bss.a1*)
        *mem.o(.bss*) /* module changed by TTControl */
        *memp.o(.bss.a4*)
        *memp.o(.bss.a2*)
        *memp.o(.bss.a1*)
        *memp.o(.bss*)
        *stats.o(.bss.a4*)
        *stats.o(.bss.a2*)
        *stats.o(.bss.a1*)
        *stats.o(.bss*)
        *netif.o(.bss.a4*)
        *netif.o(.bss.a2*)
        *netif.o(.bss.a1*)
        *netif.o(.bss*)
        *udp.o(.bss.a4*)
        *udp.o(.bss.a2*)
        *udp.o(.bss.a1*)
        *udp.o(.bss*)
        *raw.o(.bss.a4*)
        *raw.o(.bss.a2*)
        *raw.o(.bss.a1*)
        *raw.o(.bss*)
        *tcp.o(.bss.a4*)
        *tcp.o(.bss.a2*)
        *tcp.o(.bss.a1*)
        *tcp.o(.bss*)
        *tcp_in.o(.bss.a4*)
        *tcp_in.o(.bss.a2*)
        *tcp_in.o(.bss.a1*)
        *tcp_in.o(.bss*)
        *tcp_out.o(.bss.a4*)
        *tcp_out.o(.bss.a2*)
        *tcp_out.o(.bss.a1*)
        *tcp_out.o(.bss*)
        *NetSocket.o(.bss.a4*)
        *NetSocket.o(.bss.a2*)
        *NetSocket.o(.bss.a1*)
        *NetSocket.o(.bss*)
        *TcpIpTask.o(.bss.a4*)
        *TcpIpTask.o(.bss.a2*)
        *TcpIpTask.o(.bss.a1*)
        *TcpIpTask.o(.bss*)

    } > CORE_SYM(BSS)

    CORE_SEC(.lwip.data) : FLAGS(aw)
    {

        . = ALIGN(8);
        *dhcp.o(.data*)
        *udp.o(.data*)
        *raw.o(.data*)
        *tcp.o(.data*)
        *tcp_in.o(.data*)
        *tcp_out.o(.data*)

        . = ALIGN(8);
        TcpIpTaskMemEnd = .;
    }  > CORE_SYM(DATA) AT>RODATA_MEM

    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(CORE_SEC(.lwip.data))); LONG(0 + ADDR(CORE_SEC(.lwip.data))); LONG(SIZEOF(CORE_SEC(.lwip.data)));
        LONG(LOADADDR(CORE_SEC(.tcpip.data))); LONG(0 + ADDR(CORE_SEC(.tcpip.data))); LONG(SIZEOF(CORE_SEC(.tcpip.data)));
    } > RODATA_MEM

    CORE_SEC(.clear_sec) :
    {
        LONG(0 + ADDR(CORE_SEC(.lwip.bss))); LONG(SIZEOF(CORE_SEC(.lwip.bss)));
        LONG(0 + ADDR(CORE_SEC(.tcpip.bss))); LONG(SIZEOF(CORE_SEC(.tcpip.bss)));
    } > RODATA_MEM

    /* Note: Heap size has to be defined since symbol is used in standard library
     * -> e.g.: used in libos_sbrk.o (void* sbrk (size_t incr))
     * TODO: check if this is needed since own heap (PXROS Memory Class) is basically in use
     * called in: _Getmem -> malloc -> _Atrealloc -> _Atexit ->
     *          _Closreg -> _Fwprep -> (fputs, fwrite... printf)
     */
    .heap (NOLOAD) :
    {
        __HEAP = .;
        . += __HEAP_SIZE;
        __HEAP_END = .;
    } > CORE_SYM(BSS)

}