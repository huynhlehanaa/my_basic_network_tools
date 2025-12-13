# ============ CONFIGURATION ============

# Compiler
CC = gcc

# ✅ SỬA ĐƯỜNG DẪN JDK CỦA BẠN Ở ĐÂY! 
JAVA_HOME = C:/Program Files/Java/jdk-23/include/jni.h

# JNI includes
JNI_INCLUDES = -I"$(JAVA_HOME)/include" -I"$(JAVA_HOME)/include/win32"

# Project includes
INCLUDES = -Iinclude

# Libraries
LIBS = -lws2_32 -ladvapi32 -liphlpapi

# Output DLL
DLL = my_basic_network_tools.dll

# ============ SOURCE FILES ============

# Utils
UTILS_SRC = utils/network_utils.c utils/dns_utils.c

# Ping
PING_SRC = ping/ping.c ping/ping_jni.c

# DNS (chưa có jni)
DNS_SRC = dns/dns.c

# ScanIP (chưa có jni)
SCANIP_SRC = scanip/scanip.c

# Tracert (chưa có jni)
TRACERT_SRC = tracert/tracert.c

# ============ TARGETS ============

# Build DLL (chỉ ping trước)
dll:
	@echo Building DLL...
	$(CC) -shared -o $(DLL) $(UTILS_SRC) $(PING_SRC) $(INCLUDES) $(JNI_INCLUDES) $(LIBS) -Wl,--add-stdcall-alias
	@echo Done!  Output: $(DLL)

# Test standalone ping
test_ping:
	@echo Building ping_main. exe...
	$(CC) ping/ping_main.c ping/ping. c $(UTILS_SRC) -o ping_main.exe $(INCLUDES) $(LIBS)
	@echo Done! Run: ping_main.exe

# Test standalone dns
test_dns:
	@echo Building dns_main.exe... 
	$(CC) dns/dns_main.c dns/dns. c $(UTILS_SRC) -o dns_main.exe $(INCLUDES) $(LIBS)
	@echo Done! Run: dns_main.exe

# Test standalone scanip
test_scanip:
	@echo Building scanip_main.exe...
	$(CC) scanip/scanip_main.c scanip/scanip. c $(UTILS_SRC) -o scanip_main.exe $(INCLUDES) $(LIBS)
	@echo Done! Run: scanip_main.exe

# Test standalone tracert
test_tracert:
	@echo Building tracert_main.exe...
	$(CC) tracert/tracert_main.c tracert/tracert.c $(UTILS_SRC) -o tracert_main.exe $(INCLUDES) $(LIBS)
	@echo Done!  Run: tracert_main.exe

# Clean
clean:
	@echo Cleaning...
	@if exist *.dll del /Q *.dll
	@if exist *.exe del /Q *. exe
	@if exist *. o del /Q *.o
	@echo Done!

# Help
help:
	@echo Available targets:
	@echo   make dll          - Build DLL for Java
	@echo   make test_ping    - Build standalone ping
	@echo   make test_dns     - Build standalone dns
	@echo   make test_scanip  - Build standalone scanip
	@echo   make test_tracert - Build standalone tracert
	@echo   make clean        - Clean build files

. PHONY: dll test_ping test_dns test_scanip test_tracert clean help