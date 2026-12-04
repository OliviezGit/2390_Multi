cd..\..\
                                      env\_com\make.exe -f env\cenTtc2xxx\Pc\cen_ttc2xxx_pc.mk ECU_TYPE=TTC2310 clean 
:: env\_utility\HyBuildCheck.exe "2>&1"  env\_com\make.exe -f env\cenTtc2xxx\Pc\cen_ttc2xxx_pc.mk ECU_TYPE=TTC2310 all -j16
                                      env\_com\make.exe -f env\cenTtc2xxx\Pc\cen_ttc2xxx_pc.mk ECU_TYPE=TTC2310 all -j16

if errorlevel 1 (
  set fault=1
)

cd _debug\_CEN_Build_Lib\