
rem Path/name of the cloc executable. Override by passing it as the first
rem argument, e.g.: CLOC-Report.bat "D:\Tools\cloc-2.06.exe"
set CLOC_EXE=..\cloc-2.12.exe
if not "%~1"=="" set CLOC_EXE=%~1

echo CLOC Report - Generated on %date% %time% > CLOC-Report.txt

echo. >> CLOC-Report.txt
echo. >> CLOC-Report.txt
echo Examples >> CLOC-Report.txt
"%CLOC_EXE%" Examples --md >> CLOC-Report.txt

echo. >> CLOC-Report.txt
echo. >> CLOC-Report.txt
echo QtNoidApp >> CLOC-Report.txt
"%CLOC_EXE%" QtNoidApp --md >> CLOC-Report.txt

echo. >> CLOC-Report.txt
echo. >> CLOC-Report.txt
echo QtNoidCommon >> CLOC-Report.txt
"%CLOC_EXE%" QtNoidCommon --md >> CLOC-Report.txt

echo. >> CLOC-Report.txt
echo. >> CLOC-Report.txt
echo QtNoidCore >> CLOC-Report.txt
"%CLOC_EXE%" QtNoidCore --md >> CLOC-Report.txt

echo. >> CLOC-Report.txt
echo. >> CLOC-Report.txt
echo QtNoidJson >> CLOC-Report.txt
"%CLOC_EXE%" QtNoidJson --md >> CLOC-Report.txt

echo. >> CLOC-Report.txt
echo. >> CLOC-Report.txt
echo QtNoidUiCommon >> CLOC-Report.txt
"%CLOC_EXE%" QtNoidUiCommon --md >> CLOC-Report.txt

