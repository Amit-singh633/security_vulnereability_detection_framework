# 🚀 How to Run OS Security Framework - Complete Guide

## 📋 Two Ways to Run the Framework

### Method 1: 🌐 Web Interface (Easiest - No Installation)
### Method 2: 💻 Terminal/Command Line (For Development)

---

## 🌐 METHOD 1: Web Interface (Click and Use)

### Step 1: Open the Website
1. **Navigate to your project folder**: `C:\Users\amits\OneDrive\Desktop\project`
2. **Find the file**: `index.html`
3. **Double-click** `index.html` OR
   - Right-click → "Open with" → Choose your browser (Chrome, Firefox, Edge)
   - OR Drag and drop `index.html` into your browser window

### Step 2: The Framework Opens in Your Browser
- You'll see a beautiful web interface with buttons
- No installation needed - works immediately!

### Step 3: Use the Interface
**Available Actions:**
- Click **"Run All Simulations"** - Shows all attacks at once
- Click **"Buffer Overflow Attack"** - Simulates buffer overflow
- Click **"Backdoor/Trojan Attack"** - Simulates backdoor detection
- Click **"Cache Poisoning Attack"** - Simulates cache poisoning
- Click **"System Protection Status"** - Shows security protections
- Click any **Recommendation** button - Shows recovery/prevention steps

**What You'll See:**
- ✅ Real-time alerts appear automatically
- ✅ Color-coded severity levels (LOW, MEDIUM, HIGH, CRITICAL)
- ✅ Detailed recommendations
- ✅ Event log showing all activities

### Advantages:
- ✅ No setup required
- ✅ Works on any computer with a browser
- ✅ Visual and easy to understand
- ✅ Perfect for presentations

---

## 💻 METHOD 2: Terminal/Command Line (C Program)

### Prerequisites:
- **GCC Compiler** (MinGW on Windows, gcc on Linux/Mac)
- **Terminal/Command Prompt**

### Step 1: Build the Program

**On Windows:**
```batch
# Open Command Prompt or PowerShell in project folder
windows_build.bat
```

**On Linux/macOS:**
```bash
make
```

**Manual Build:**
```bash
gcc -Wall -Wextra -std=c11 -g -D_WIN32 main.c os_security_framework.c -o os_security_framework.exe
```

### Step 2: Run the Program

**Option A: Automated Demo (Recommended for Quick Test)**
```batch
# Windows
os_security_framework.exe --test-all

# Linux/macOS
./os_security_framework --test-all
```

This runs all attack simulations automatically and shows:
- All three vulnerability detections
- Generated alerts
- Recommendations

**Option B: Interactive Menu**
```batch
# Windows
os_security_framework.exe

# Linux/macOS
./os_security_framework
```

### Step 3: Use the Interactive Menu

You'll see a menu:
```
========== OS SECURITY FRAMEWORK ==========
1. Simulate Buffer Overflow Attack
2. Simulate Backdoor/Trojan Attack
3. Simulate Cache Poisoning Attack
4. Run All Attack Simulations
5. Display All Security Alerts
6. Display Recommendations by Type
7. Start Continuous Monitoring
8. Stop Continuous Monitoring
9. Show System Protection Status
0. Exit
```

**How to Use:**
1. Type a number (1-9) and press Enter
2. Follow the prompts
3. View results in the terminal
4. Check `security_framework.log` for detailed logs

### Menu Options Explained:

**1-3: Individual Attack Simulations**
- Tests one specific vulnerability type
- Shows detection and alert

**4: Run All Simulations**
- Tests all three vulnerabilities
- Complete demonstration

**5: Display All Alerts**
- Shows all generated security alerts
- Includes severity, timestamp, description

**6: Display Recommendations**
- Choose vulnerability type (1-3)
- Shows recovery and prevention measures

**7-8: Continuous Monitoring**
- Starts/stops background monitoring thread
- Monitors system in real-time

**9: System Protection Status**
- Shows Stack Canary status
- Shows ASLR status
- Shows NX Bit status

**0: Exit**
- Cleanly shuts down the framework

---

## 📊 Comparison: Web vs Terminal

| Feature | Web Interface | Terminal |
|---------|---------------|----------|
| **Setup** | None - just open HTML | Requires compilation |
| **Ease of Use** | Click buttons | Type menu numbers |
| **Visual Appeal** | Modern UI, colors | Text-based |
| **Best For** | Presentations, demos | Development, learning |
| **Platform** | Any browser | Windows/Linux/Mac |
| **Speed** | Instant | Need to compile first |

---

## 🎯 Quick Start Guide

### For Presentation (Use Web):
1. Open `index.html` in browser
2. Click "Run All Simulations"
3. Show alerts and recommendations

### For Development (Use Terminal):
1. Run `windows_build.bat` (Windows) or `make` (Linux/Mac)
2. Run `os_security_framework.exe --test-all`
3. Or use interactive menu: `os_security_framework.exe`

---

## 📁 Files Generated

**Web Interface:**
- No files created (everything runs in browser)

**Terminal Program:**
- `os_security_framework.exe` (Windows) or `os_security_framework` (Linux/Mac) - Executable
- `security_framework.log` - Event log file

---

## 🆘 Troubleshooting

### Web Interface Not Working?
- ✅ Make sure you're opening `index.html` (not just viewing the folder)
- ✅ Try a different browser (Chrome recommended)
- ✅ Check if JavaScript is enabled

### Terminal Build Failed?
- ✅ Make sure GCC is installed
- ✅ Check if all source files are present
- ✅ Try manual compilation command

### Program Won't Run?
- ✅ Make sure you compiled successfully
- ✅ Check if executable exists
- ✅ Try running from command line with full path

---

## 💡 Tips

1. **For Presentations**: Use web interface - it's more impressive
2. **For Learning**: Use terminal to see how code works
3. **Best Practice**: Show both to demonstrate versatility
4. **Backup Plan**: Have both ready in case one doesn't work

---

## 🎓 For Your Presentation

**Recommended Flow:**
1. **Start with Web Interface** (2-3 minutes)
   - Show visual appeal
   - Run simulations
   - Show alerts

2. **Show Terminal Version** (2 minutes)
   - Explain this is the "real" implementation
   - Show code compilation
   - Demonstrate command-line interface

3. **Compare Both** (1 minute)
   - Explain when to use each
   - Highlight advantages

---

**Both methods work perfectly! Choose based on your needs! 🚀**

