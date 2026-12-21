CXXFLAGS = /nologo /EHsc /std:c++14 /Iinclude /utf-8

SRC_DIR = src
OBJ_DIR = obj
TARGET = LibraryManagement.exe

all: copy_data $(TARGET)

$(TARGET):
	@if not exist $(OBJ_DIR) mkdir $(OBJ_DIR)
	@call <<build_x86.bat
@echo off
if exist "%VCToolsInstallDir%..\..\Auxiliary\Build\vcvars32.bat" (
    call "%VCToolsInstallDir%..\..\Auxiliary\Build\vcvars32.bat" > nul
)
cl $(CXXFLAGS) $(SRC_DIR)\*.cpp /Fo$(OBJ_DIR)\ /Fe$(TARGET)
<<

copy_data:
	@if not exist DataMacDinh (mkdir DataMacDinh & xcopy /E /I /Y "data\DataMacDinh" "DataMacDinh" > nul)

run: all
	$(TARGET)

clean:
	-@if exist $(OBJ_DIR) rmdir /S /Q $(OBJ_DIR)
	-@if exist $(TARGET) del /F /Q $(TARGET)
	-@if exist build_x86.bat del /F /Q build_x86.bat
	-@if exist DataMacDinh rmdir /S /Q DataMacDinh
	-@if exist Backup rmdir /S /Q Backup
	-@if exist FileChuyenBiet rmdir /S /Q FileChuyenBiet