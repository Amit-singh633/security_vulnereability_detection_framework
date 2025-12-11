# Quick Start Guide

## Windows Users

### Option 1: Using MinGW/MSYS2

1. Install MinGW-w64 or MSYS2
2. Open terminal in project directory
3. Run:
   ```batch
   windows_build.bat
   ```
4. Execute:
   ```batch
   os_security_framework.exe
   ```

### Option 2: Using WSL (Windows Subsystem for Linux)

1. Open WSL terminal
2. Navigate to project directory:
   ```bash
   cd /mnt/c/Users/amits/OneDrive/Desktop/project
   ```
3. Build:
   ```bash
   make
   ```
4. Run:
   ```bash
   ./os_security_framework
   ```

## Linux/macOS Users

1. Open terminal in project directory
2. Build:
   ```bash
   make
   ```
3. Run:
   ```bash
   ./os_security_framework
   ```

## Quick Test

Run automated tests:
```bash
./os_security_framework --test-all
```

This will simulate all attack types and display alerts and recommendations.

## Example Usage

1. Start the program
2. Select option `4` to run all attack simulations
3. Select option `5` to view all generated alerts
4. Select option `6` to view recovery recommendations
5. Select option `9` to check system protection status

## Files Created

- `security_framework.log` - Log file with all security events
- All security alerts and recommendations are displayed in the console

