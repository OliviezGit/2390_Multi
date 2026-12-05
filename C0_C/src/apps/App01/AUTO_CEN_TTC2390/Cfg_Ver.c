//**************************************************************************************************
//! @crc        3461243935
//! @file       Cfg_Ver.c
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App01
//! @AppId      eb75cebe-9397-42e7-b4bc-9ca472c14832
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Pattern    1.3.3
//! @Subpattern ----
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-05 19:10:43   HYDAC/HCP-CC
//**************************************************************************************************

// INCLUDES ========================================================================================
#include <ItfCoreVer.h>

// GLOBAL VARIABLES ================================================================================
//Software Module Name: SWMain
TVerInf gVer_tInf = 
{
    // Environment Information ---------------------------------------------------------------------
    "06-06",                                                //achHistory             - Project History Version  

    // Machine Access Protection ------------------------------------------------------------------
    "HY1234HY",                                             //achVehicleCode         - Vehicle Code 
    
    // Vehicle Identification --------------------------------------------------------------------- 
    "HYDAC Internat.",                                      //achManufacturer        - Vehicle Manufacturer Name / Fahrzeughersteller                     
    "Potsdam",                                              //achManuLocation        - Vehicle Manufacturing Location / Fahrzeug Produktionsstandort      
    "Demo NJP",                                             //achBrand               - Brand Name / Markenname                                            
    "425-01",                                               //achType                - Vehicle Type / Fahrzeugtyp (z.B. 416-01)                           
    "SAP 001",                                              //achVehPartNo           - Vehicle Part Number / SAP Materialnummer Fahrzeuggrupp (SAP)       
    "Demo Machine",                                         //achVehSalesName        - Vehicle Sales Name / Verkaufsbezeichnung (z.B: Zero Emission 803)  
    "0",                                                    //achVehSerNo            - Vehicle Serial Number / Fahrgestellnummer                          
    "05.12.2026",                                           //achVehProdDate         - Production Date / Produktionsdatum                                 
    "19:10:43",                                             //achVehProdTime         - Production Time / Produktionszeit                                  
    "20 km/h",                                              //achVehMaxSpeed         - Vehicle Maximum Speed / Maximale Fahrgeschwindigkeit               
    "Production Code",                                      //achVehProdCode         - Complete Production Code / Vollstaendiger Produktionskode
    "425-01",                                               //achVehProdType         - SAP Product Type Customer / SAP Produkttyp Kunde    
    
    // Application Software ----------------------------------------------------------------------
    {  
        0,                                                  //u8Major                - Major Software Version Number
        0,                                                  //u8Minor                - Minor Software Version Number
        0,                                                  //u8Index                - Software Version Index
        0,                                                  //u16DevStp              - Software Development Step    
        "-",                                                //achDate[10+1]          - Creation Date - eg: '01.01.2011'
        "-"                                                 //achTime[8+1]           - Creation Time - eg: '00:00:00'
    }, 
    "-",                                                    // achAppHydSwNo         - Hydac Application Software Part Numbers / Hydac Applikations-Software Materialnummern
    {
        "-",                                                // achAppSwPartNo Customer SW Part Number/ Kunden Software Materialnummer             
        "-",                                                // achAppSwPartNo Customer SW Version Number/ Kunden Software Versionsnummer          
        "-",                                                // achAppSwPartNo Customer Parameter Part Number/ Kunden Parameter Materialnummer     
        "-"                                                 // achAppSwPartNo Customer Parameter Version Number/ Kunden Parameter Versionsnummer  
    },
    // SAP Information -----------------------------------------------------------------------------
    0,                                                      //u32SapArtCodeApp 
    0,                                                      //u32SapArtCodeCore 
   
   // Detail Software Informations ----------------------------------------------------------------
    {   // FrameSoftware Version Information
        0,                                                  //u8Major                - Major Software Version Number
        0,                                                  //u8Minor                - Minor Software Version Number
        0,                                                  //u8Index                - Software Version Index
        0,                                                  //u8DbParIdx             - Database Parameter Index
        0,                                                  //u8FlaParIdx            - Factory Flash Data Index
        8,                                                  //u16DevStp              - Software Development Step    
        "05.12.2026",                                       //achDate[10+1]          - Creation Date - eg: '01.01.2011'
        "19:10:43"                                          //achTime[8+1]           - Creation Time - eg: '00:00:00'
    },
    {   // Software Hcp-Bios Version Information
        0xFF,                                               //u8Major                - Major Software Version Number
        0xFF,                                               //u8Minor                - Minor Software Version Number
        0xFF,                                               //u8Index                - Software Version Index
        0xFFFF,                                             //u16DevStp              - Software Development Step    
        "-",                                                //achDate[10+1]          - Creation Date - eg: '01.01.2011'
        "-"                                                 //achTime[8+1]           - Creation Time - eg: '00:00:00'
    },
    {   // Software Ecu-Bios/Cds-Rts Version Information 
        0xFF,                                               // u8Major               -  Major Software Version Number
        0xFF,                                               // u8Minor               - Minor Software Version Number
        0xFFFF                                              // u16DevStp             - Software Development Step  
    },
    {   // Software IO-Driver Version Information
        0xFF,                                               // u8Major               - Major Software Version Number
        0xFF,                                               // u8Minor               - Minor Software Version Number
        0xFFFF                                              // u16DevStp             - Software Development Step  
    },
    {  // Software MinmodulVersion Information
        0xFF,                                               // u8Major               - Major Software Version Number
        0xFF,                                               // u8Minor               - Minor Software Version Number
        0xFFFF                                              // u16DevStp             - Software Development Step  
    },
    {  // Compiler Version Information
        "-",                                                //achSupplier[32+1]      - Compiler Supplier
        "-",                                                //achVersion[32+1]       - Compiler Version
        0xFFFF                                              //u16BuildProcNo         - Build Process Number
    },
     // Controller Information  --------------------------------------------------------------------
    "-",                                                    //achEcuType[32+1]       - Controller Type
    "-",                                                    //achEcuVerNo[32+1]      - Controller Version Number 'xx.xx'
    "-",                                                    //achEcuSerNo[32+1]      - Controller Serial Number  'xxxxxxxxxxx'
    
    "",                                                     // achEcuPartNo           Controller Part Number / Materialnummer Steuergeraet (Hydac)
    "HY-TTC 2390 - 00",                                     // Part Number for Assembly Controller (incl. Application SW) / Materialnummer Baugruppe Steuergeraet (Kunde) 
    "",                                                     // achEcuSapPartNo        Controller Customer Part Number / Kunden-Materialnummer Steuergeraet (SAP)
    "",                                                     // achEcuSapVerNo         Controller Customer Version Number / Kunden-Versionsnummer Steuergeraet (SAP)
    
    {   // Watchdog Hardware Version Information
        0xFF,                                               // u8Major               - Major Software Version Number
        0xFF,                                               // u8Minor               - Minor Software Version Number
        0xFFFF                                              // u16DevStp             - Software Development Step  
    },
    {   // Flash stamp
        0,                                                  //u16Year                - Major Software Version Number
        0,                                                  //u8Month                - Minor Software Version Number
        0,                                                  //u8Day                  - Software Version Index
        0,                                                  //u8Hour                 - Software Development Step    
        0,                                                  //u8Minute               - Software Development Step    
    },
    // Controller HCP-Environment Information ------------------------------------------------------
    {   // Nvmem Storage
        0,                                                  //u32EcuLastRunTime      - Last run time
        0,                                                  //u32EcuOnSwitch         - Count of On/Off switch Cycles
        0,                                                  //u32NvmDbStoreCnt       - Count of nvmem store processe
        0,                                                  //u32NvmMemStoreCnt      - Count of nvmem mem field store cycles counts
        0,                                                  //u32NvmErrStoreCnt      - Count of nvmem errors store cycle counts
        0,                                                  //u8RestartReaInfo       - Reason for the last restart info
        0,                                                  //u8RestartReaDetail     - Reason for the last restart info in detail
    },
    // Hcp-Code-Creater Version + Environment -------------------------------------------------------
    "C-Code",                                               //achEnvVer[8]           - Environment OS
    "4-1-1",                                                //achExeVer[8]           - Executable Tool Version      
    "1-3-3",                                                //achPatVer[8]           - Pattern Version  
    
    2546031397U,                                            //u32ErrHstFileCrc       - MST Error Definition File Check Number
    1265877438U,                                            //u32IomHstFileCrc       - MST Pin Definition File Check Number
    2667250347U,                                            //u32TbcMstFileCrc       - MST 'Licence List' File Check Number
    
    // Auto Generate Code - FRAME_CRC_STOP
    0,                                                      //u32AutoCodePreCrc //!< Auto Code Crc
    0,                                                      //u32AutCodePostCrc //!< Auto Code Crc
    
    // Check Core-Frame
    {
        10,                                                 //u8Major                - Major Software Version Number
        0,                                                  //u8Minor                - Minor Software Version Number
        VER_DIGIT_DONTCARE_U8,                              //u8Index                - Software Version Index
        VER_DIGIT_DONTCARE_U16                              //u16DevStp              - Software Development Step
    }
};
