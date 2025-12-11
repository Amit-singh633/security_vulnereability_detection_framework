// OS Security Framework - Web Implementation
let alerts = [];
let alertCounter = 0;

// Initialize on page load
document.addEventListener('DOMContentLoaded', function() {
    updateLogTime();
    logEvent('Security Framework initialized', 'low');
});

// Update log time display
function updateLogTime() {
    const now = new Date();
    const timeStr = now.toLocaleString();
    const timeElement = document.getElementById('logTime');
    if (timeElement) {
        timeElement.textContent = timeStr;
    }
}

// Log event to log panel
function logEvent(message, severity = 'low') {
    const logContainer = document.getElementById('logContainer');
    const entry = document.createElement('div');
    entry.className = 'log-entry';
    
    const now = new Date();
    const timeStr = now.toLocaleTimeString();
    
    entry.innerHTML = `
        <span class="log-time">[${timeStr}]</span>
        <span class="log-severity severity-${severity}">[${severity.toUpperCase()}]</span>
        <span class="log-message">${message}</span>
    `;
    
    logContainer.appendChild(entry);
    logContainer.scrollTop = logContainer.scrollHeight;
}

// Create alert
function createAlert(type, severity, description, resource) {
    alertCounter++;
    const alert = {
        id: alertCounter,
        type: type,
        severity: severity,
        description: description,
        resource: resource,
        timestamp: new Date()
    };
    
    alerts.push(alert);
    displayAlerts();
    logEvent(`ALERT: ${description}`, severity);
}

// Display all alerts
function displayAlerts() {
    const container = document.getElementById('alertsContainer');
    const countBadge = document.getElementById('alertCount');
    
    countBadge.textContent = alerts.length;
    
    if (alerts.length === 0) {
        container.innerHTML = '<p class="no-alerts">No alerts yet. Run an attack simulation to see alerts.</p>';
        return;
    }
    
    container.innerHTML = alerts.map(alert => {
        const typeNames = {
            'buffer': 'Buffer Overflow',
            'backdoor': 'Backdoor/Trojan',
            'cache': 'Cache Poisoning'
        };
        
        return `
            <div class="alert severity-${alert.severity}">
                <div class="alert-header">
                    <span class="alert-type">${typeNames[alert.type] || alert.type}</span>
                    <span class="alert-severity ${alert.severity}">${alert.severity.toUpperCase()}</span>
                </div>
                <div class="alert-time">${alert.timestamp.toLocaleString()}</div>
                <div class="alert-description">${alert.description}</div>
                <div class="alert-resource">Resource: ${alert.resource}</div>
            </div>
        `;
    }).join('');
    
    container.scrollTop = container.scrollHeight;
}

// Clear alerts
function clearAlerts() {
    alerts = [];
    alertCounter = 0;
    displayAlerts();
    logEvent('All alerts cleared', 'low');
}

// Clear log
function clearLog() {
    const logContainer = document.getElementById('logContainer');
    logContainer.innerHTML = '';
    logEvent('Log cleared', 'low');
}

// Simulate Buffer Overflow
function simulateBufferOverflow() {
    logEvent('Simulating buffer overflow attack...', 'medium');
    
    setTimeout(() => {
        const bufferSize = 32;
        const writeSize = 100;
        
        if (writeSize > bufferSize) {
            createAlert(
                'buffer',
                'critical',
                `Buffer overflow detected: Attempted to write ${writeSize} bytes to ${bufferSize} byte buffer`,
                'Stack/Heap Memory'
            );
            
            logEvent('Buffer overflow detected: write size exceeds buffer capacity', 'high');
            showRecommendations('buffer');
        }
    }, 500);
}

// Simulate Backdoor
function simulateBackdoor() {
    logEvent('Simulating backdoor/trojan attack...', 'medium');
    
    setTimeout(() => {
        createAlert(
            'backdoor',
            'critical',
            "Backdoor detected: Process 'suspicious_backdoor.exe' (PID: 12345) listening on port 4444 from IP 192.168.1.100",
            'Network/Process'
        );
        
        logEvent('Backdoor detected: Suspicious process and network activity', 'critical');
        showRecommendations('backdoor');
    }, 500);
}

// Simulate Cache Poisoning
function simulateCachePoisoning() {
    logEvent('Simulating cache poisoning attack...', 'medium');
    
    setTimeout(() => {
        createAlert(
            'cache',
            'high',
            "DNS cache poisoning detected: Domain 'example.com' resolves to malicious IP 192.168.1.200",
            'DNS/ARP Cache'
        );
        
        logEvent('DNS cache poisoning detected: Malicious cache entries found', 'high');
        showRecommendations('cache');
    }, 500);
}

// Run all simulations
function runAllSimulations() {
    logEvent('Running all attack simulations...', 'medium');
    clearAlerts();
    
    setTimeout(() => simulateBufferOverflow(), 300);
    setTimeout(() => simulateBackdoor(), 1500);
    setTimeout(() => simulateCachePoisoning(), 2700);
}

// Show System Protection Status
function showProtectionStatus() {
    const panel = document.getElementById('protectionPanel');
    panel.classList.remove('hidden');
    
    // Simulate checking protection status
    document.getElementById('stackCanary').textContent = 'Checking...';
    document.getElementById('stackCanary').className = 'status-badge checking';
    document.getElementById('aslr').textContent = 'Checking...';
    document.getElementById('aslr').className = 'status-badge checking';
    document.getElementById('nxBit').textContent = 'Checking...';
    document.getElementById('nxBit').className = 'status-badge checking';
    
    logEvent('Checking system protection status...', 'low');
    
    setTimeout(() => {
        // Simulated results (in real implementation, these would be actual system checks)
        const stackCanaryEnabled = Math.random() > 0.3;
        const aslrEnabled = Math.random() > 0.2;
        const nxBitEnabled = Math.random() > 0.4;
        
        updateProtectionStatus('stackCanary', stackCanaryEnabled);
        updateProtectionStatus('aslr', aslrEnabled);
        updateProtectionStatus('nxBit', nxBitEnabled);
        
        logEvent('System protection status checked', 'low');
    }, 1000);
}

function updateProtectionStatus(elementId, enabled) {
    const element = document.getElementById(elementId);
    element.textContent = enabled ? 'ENABLED' : 'DISABLED';
    element.className = `status-badge ${enabled ? 'enabled' : 'disabled'}`;
}

// Show Recommendations
function showRecommendations(type) {
    const panel = document.getElementById('recommendationsPanel');
    const title = document.getElementById('recommendationTitle');
    const content = document.getElementById('recommendationsContent');
    
    panel.classList.remove('hidden');
    
    const recommendations = {
        buffer: {
            title: 'Buffer Overflow - Recommendations',
            recovery: [
                'Terminate affected process',
                'Clear corrupted memory regions',
                'Restart affected service with safe parameters',
                'Review and patch vulnerable code'
            ],
            prevention: [
                'Enable stack canaries (-fstack-protector)',
                'Enable ASLR (Address Space Layout Randomization)',
                'Enable NX bit (No Execute)',
                'Use bounds checking libraries',
                'Code review and static analysis',
                'Regular security updates'
            ]
        },
        backdoor: {
            title: 'Backdoor/Trojan - Recommendations',
            recovery: [
                'Isolate affected system from network',
                'Kill suspicious process (kill -9 <PID>)',
                'Block suspicious IPs and ports (iptables/firewall)',
                'Scan for remaining backdoor files',
                'Restore from clean backup if compromised',
                'Change all passwords and keys'
            ],
            prevention: [
                'Use process monitoring tools (ps, top, htop)',
                'Monitor network connections (netstat, ss)',
                'Install and configure IDS/IPS',
                'Regular system scans with antivirus/rootkit scanners',
                'Limit network access with firewalls',
                'Enable file integrity monitoring (AIDE, Tripwire)',
                'Implement least privilege access control'
            ]
        },
        cache: {
            title: 'Cache Poisoning - Recommendations',
            recovery: [
                'Flush DNS cache (sudo systemd-resolve --flush-caches)',
                'Flush ARP cache (arp -d or ip -s -s neigh flush all)',
                'Verify DNS records with authoritative servers',
                'Update DNS resolver configuration',
                'Check router/switch ARP tables'
            ],
            prevention: [
                'Use DNSSEC for DNS validation',
                'Configure DNS over TLS/HTTPS',
                'Use static ARP entries for critical hosts',
                'Monitor DNS/ARP cache for anomalies',
                'Implement network segmentation',
                'Use trusted DNS servers only',
                'Enable ARP spoofing detection'
            ]
        }
    };
    
    const rec = recommendations[type];
    if (!rec) return;
    
    title.textContent = rec.title;
    
    content.innerHTML = `
        <div class="recommendations">
            <div class="recovery">
                <h4>Recovery Actions:</h4>
                <ul>
                    ${rec.recovery.map(item => `<li>${item}</li>`).join('')}
                </ul>
            </div>
            <div class="prevention">
                <h4>Prevention Measures:</h4>
                <ul>
                    ${rec.prevention.map(item => `<li>${item}</li>`).join('')}
                </ul>
            </div>
        </div>
    `;
    
    // Scroll to recommendations panel
    panel.scrollIntoView({ behavior: 'smooth', block: 'nearest' });
    
    logEvent(`Showing recommendations for ${type} vulnerability`, 'low');
}

