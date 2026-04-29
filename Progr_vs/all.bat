make -s clean
make -s -j 10 all
JLink.exe -Device STM32F030F4 -If SWD -Speed 4000 JLink\\FlashMCU.jlink
pause