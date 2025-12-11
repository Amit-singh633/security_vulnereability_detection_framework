#include "os_security_framework.h"
#include <errno.h>

#ifdef _WIN32
    #include <io.h>
    #include <windows.h>
    #define pthread_create(thread, attr, func, arg) \
        ((*(thread) = (HANDLE)_beginthreadex(NULL, 0, (void(*)(void*))func, arg, 0, NULL)) ? 0 : -1)
    #define pthread_join(thread, retval) \
        (WaitForSingleObject(thread, INFINITE) == WAIT_OBJECT_0 ? 0 : -1)
#else
    #include <sys/stat.h>
    #include <fcntl.h>
#endif

// Global framework instance
static SecurityFramework *g_framework = NULL;

// Initialize the security framework
void init_framework(SecurityFramework *framework) {
    if (!framework) return;
    
    memset(framework, 0, sizeof(SecurityFramework));
    framework->alert_count = 0;
    framework->recommendation_count = 0;
    framework->monitoring_active = 0;
    
    // Open log file
    framework->log_file = fopen("security_framework.log", "a");
    if (!framework->log_file) {
        framework->log_file = stdout;
    }
    
    g_framework = framework;
    
    log_event(framework, "Security Framework initialized", SEVERITY_LOW);
    
    // Initialize recommendations
    generate_recommendations(framework, VULN_BUFFER_OVERFLOW);
    generate_recommendations(framework, VULN_BACKDOOR);
    generate_recommendations(framework, VULN_CACHE_POISONING);
}

// Cleanup framework resources
void cleanup_framework(SecurityFramework *framework) {
    if (!framework) return;
    
    stop_monitoring(framework);
    
    if (framework->log_file && framework->log_file != stdout) {
        fclose(framework->log_file);
    }
    
    log_event(framework, "Security Framework shutdown", SEVERITY_LOW);
    memset(framework, 0, sizeof(SecurityFramework));
}

// Log events to file and console
void log_event(SecurityFramework *framework, const char *event, SeverityLevel severity) {
    if (!framework || !event) return;
    
    time_t now = time(NULL);
    char *time_str = ctime(&now);
    time_str[strlen(time_str) - 1] = '\0'; // Remove newline
    
    const char *severity_str[] = {"", "LOW", "MEDIUM", "HIGH", "CRITICAL"};
    
    char log_msg[MAX_LOG_SIZE];
    snprintf(log_msg, sizeof(log_msg), "[%s] [%s] %s\n", 
             time_str, severity_str[severity], event);
    
    if (framework->log_file) {
        fprintf(framework->log_file, "%s", log_msg);
        fflush(framework->log_file);
    }
    
    printf("%s", log_msg);
}

// Initialize buffer overflow detector
void init_buffer_overflow_detector(BufferOverflowDetector *detector) {
    if (!detector) return;
    
    memset(detector, 0, sizeof(BufferOverflowDetector));
    detector->buffer_size = 64; // Default buffer size
    detector->stack_canary_enabled = 0; // Simulated - would check actual system
    detector->aslr_enabled = 0;
    detector->nx_bit_enabled = 0;
    
    // Simulated protection checks
    #ifdef __SSP__
    detector->stack_canary_enabled = 1;
    #endif
    
    #ifdef __PIE__
    detector->aslr_enabled = 1;
    #endif
}

// Detect buffer overflow
int detect_buffer_overflow(BufferOverflowDetector *detector, size_t write_size, size_t buffer_size) {
    if (!detector) return 0;
    
    detector->write_size = write_size;
    detector->buffer_size = buffer_size;
    
    // Detection logic: check if write exceeds buffer size
    if (write_size > buffer_size) {
        return 1; // Overflow detected
    }
    
    // Check for stack canary violation (simulated)
    if (detector->stack_canary_enabled && write_size > buffer_size * 2) {
        return 1;
    }
    
    return 0;
}

// Simulate buffer overflow attack
void simulate_buffer_overflow(SecurityFramework *framework, BufferOverflowDetector *detector) {
    if (!framework || !detector) return;
    
    log_event(framework, "Simulating buffer overflow attack...", SEVERITY_MEDIUM);
    
    size_t buffer_size = 32;
    size_t overflow_size = 100; // Intentionally larger than buffer
    
    if (detect_buffer_overflow(detector, overflow_size, buffer_size)) {
        create_alert(framework, VULN_BUFFER_OVERFLOW, SEVERITY_HIGH,
                    "Buffer overflow detected: write size exceeds buffer capacity",
                    "Memory buffer", 1);
        handle_buffer_overflow(framework, detector);
    }
}

// Handle detected buffer overflow
void handle_buffer_overflow(SecurityFramework *framework, BufferOverflowDetector *detector) {
    if (!framework || !detector) return;
    
    log_event(framework, "Handling buffer overflow incident", SEVERITY_HIGH);
    
    char alert_msg[MAX_ALERT_SIZE];
    snprintf(alert_msg, sizeof(alert_msg), 
            "Buffer overflow detected: Attempted to write %lu bytes to %lu byte buffer",
            (unsigned long)detector->write_size, (unsigned long)detector->buffer_size);
    
    create_alert(framework, VULN_BUFFER_OVERFLOW, SEVERITY_CRITICAL,
                alert_msg, "Stack/Heap Memory", 1);
    
    print_recovery_actions(framework, VULN_BUFFER_OVERFLOW);
}

// Initialize backdoor detector
void init_backdoor_detector(BackdoorDetector *detector) {
    if (!detector) return;
    
    memset(detector, 0, sizeof(BackdoorDetector));
    detector->suspicious_pid = -1;
    detector->hidden_process = 0;
    detector->unusual_network_activity = 0;
}

// Detect backdoor/trojan
int detect_backdoor(SecurityFramework *framework, BackdoorDetector *detector) {
    if (!framework || !detector) return 0;
    
    int detected = 0;
    
    // Check for suspicious network ports (simulated)
    if (detector->suspicious_port[0] != '\0') {
        // Common backdoor ports: 4444, 31337, 12345, etc.
        int port = atoi(detector->suspicious_port);
        if (port == 4444 || port == 31337 || port == 12345 || port == 1337) {
            detected = 1;
            detector->unusual_network_activity = 1;
        }
    }
    
    // Check for hidden processes (simulated)
    if (detector->hidden_process) {
        detected = 1;
    }
    
    // Check for processes with suspicious names
    if (strstr(detector->process_name, "backdoor") ||
        strstr(detector->process_name, "trojan") ||
        strstr(detector->process_name, "rootkit")) {
        detected = 1;
    }
    
    return detected;
}

// Simulate backdoor attack
void simulate_backdoor(SecurityFramework *framework, BackdoorDetector *detector) {
    if (!framework || !detector) return;
    
    log_event(framework, "Simulating backdoor/trojan attack...", SEVERITY_MEDIUM);
    
    // Simulate suspicious backdoor activity
    strncpy(detector->process_name, "suspicious_backdoor.exe", sizeof(detector->process_name) - 1);
    strncpy(detector->suspicious_port, "4444", sizeof(detector->suspicious_port) - 1);
    strncpy(detector->suspicious_ip, "192.168.1.100", sizeof(detector->suspicious_ip) - 1);
    detector->hidden_process = 1;
    detector->suspicious_pid = 12345;
    
    if (detect_backdoor(framework, detector)) {
        handle_backdoor(framework, detector);
    }
}

// Handle detected backdoor
void handle_backdoor(SecurityFramework *framework, BackdoorDetector *detector) {
    if (!framework || !detector) return;
    
    log_event(framework, "Handling backdoor/trojan incident", SEVERITY_CRITICAL);
    
    char alert_msg[MAX_ALERT_SIZE];
    snprintf(alert_msg, sizeof(alert_msg),
            "Backdoor detected: Process '%s' (PID: %lu) listening on port %s from IP %s",
            detector->process_name, (unsigned long)detector->suspicious_pid,
            detector->suspicious_port, detector->suspicious_ip);
    
    create_alert(framework, VULN_BACKDOOR, SEVERITY_CRITICAL,
                alert_msg, "Network/Process", 1);
    
    print_recovery_actions(framework, VULN_BACKDOOR);
}

// Initialize cache poisoning detector
void init_cache_poisoning_detector(CachePoisoningDetector *detector) {
    if (!detector) return;
    
    memset(detector, 0, sizeof(CachePoisoningDetector));
    detector->dns_cache_poisoned = 0;
    detector->arp_cache_poisoned = 0;
    detector->poisoning_time = 0;
}

// Detect cache poisoning
int detect_cache_poisoning(SecurityFramework *framework, CachePoisoningDetector *detector) {
    if (!framework || !detector) return 0;
    
    // Check DNS cache poisoning
    if (detector->dns_cache_poisoned) {
        // Verify if domain resolves to unexpected IP
        if (strcmp(detector->malicious_ip, "0.0.0.0") != 0 &&
            strcmp(detector->malicious_ip, "") != 0) {
            return 1;
        }
    }
    
    // Check ARP cache poisoning
    if (detector->arp_cache_poisoned) {
        return 1;
    }
    
    return 0;
}

// Simulate cache poisoning attack
void simulate_cache_poisoning(SecurityFramework *framework, CachePoisoningDetector *detector) {
    if (!framework || !detector) return;
    
    log_event(framework, "Simulating cache poisoning attack...", SEVERITY_MEDIUM);
    
    // Simulate DNS cache poisoning
    strncpy(detector->poisoned_domain, "example.com", sizeof(detector->poisoned_domain) - 1);
    strncpy(detector->malicious_ip, "192.168.1.200", sizeof(detector->malicious_ip) - 1);
    detector->dns_cache_poisoned = 1;
    detector->poisoning_time = time(NULL);
    
    if (detect_cache_poisoning(framework, detector)) {
        handle_cache_poisoning(framework, detector);
    }
}

// Handle detected cache poisoning
void handle_cache_poisoning(SecurityFramework *framework, CachePoisoningDetector *detector) {
    if (!framework || !detector) return;
    
    log_event(framework, "Handling cache poisoning incident", SEVERITY_HIGH);
    
    char alert_msg[MAX_ALERT_SIZE];
    if (detector->dns_cache_poisoned) {
        snprintf(alert_msg, sizeof(alert_msg),
                "DNS cache poisoning detected: Domain '%s' resolves to malicious IP %s",
                detector->poisoned_domain, detector->malicious_ip);
    } else if (detector->arp_cache_poisoned) {
        snprintf(alert_msg, sizeof(alert_msg),
                "ARP cache poisoning detected: ARP table contains spoofed entries");
    }
    
    create_alert(framework, VULN_CACHE_POISONING, SEVERITY_HIGH,
                alert_msg, "DNS/ARP Cache", 1);
    
    print_recovery_actions(framework, VULN_CACHE_POISONING);
}

// Create security alert
void create_alert(SecurityFramework *framework, VulnerabilityType type, SeverityLevel severity,
                  const char *description, const char *resource, int is_detected) {
    if (!framework || !description || framework->alert_count >= 100) return;
    
    SecurityAlert *alert = &framework->alerts[framework->alert_count];
    alert->vuln_type = type;
    alert->severity = severity;
    alert->timestamp = time(NULL);
    alert->detected = is_detected;
    
    strncpy(alert->description, description, MAX_ALERT_SIZE - 1);
    alert->description[MAX_ALERT_SIZE - 1] = '\0';
    
    if (resource) {
        strncpy(alert->affected_resource, resource, MAX_ALERT_SIZE - 1);
        alert->affected_resource[MAX_ALERT_SIZE - 1] = '\0';
    } else {
        alert->affected_resource[0] = '\0';
    }
    
    framework->alert_count++;
    
    // Log the alert
    char log_msg[MAX_LOG_SIZE];
    snprintf(log_msg, sizeof(log_msg), "ALERT: %s [Resource: %s]", description, resource ? resource : "Unknown");
    log_event(framework, log_msg, severity);
}

// Display all alerts
void display_alerts(SecurityFramework *framework) {
    if (!framework) return;
    
    printf("\n========== SECURITY ALERTS ==========\n");
    printf("Total Alerts: %d\n\n", framework->alert_count);
    
    const char *type_names[] = {"", "Buffer Overflow", "Backdoor/Trojan", "Cache Poisoning"};
    const char *severity_names[] = {"", "LOW", "MEDIUM", "HIGH", "CRITICAL"};
    
    for (int i = 0; i < framework->alert_count; i++) {
        SecurityAlert *alert = &framework->alerts[i];
        char *time_str = ctime(&alert->timestamp);
        if (time_str) {
            time_str[strlen(time_str) - 1] = '\0';
        }
        
        printf("Alert #%d:\n", i + 1);
        printf("  Type: %s\n", type_names[alert->vuln_type]);
        printf("  Severity: %s\n", severity_names[alert->severity]);
        printf("  Time: %s\n", time_str ? time_str : "Unknown");
        printf("  Description: %s\n", alert->description);
        printf("  Resource: %s\n", alert->affected_resource);
        printf("  Status: %s\n\n", alert->detected ? "DETECTED" : "SIMULATED");
    }
    printf("=====================================\n\n");
}

// Generate recommendations for vulnerabilities
void generate_recommendations(SecurityFramework *framework, VulnerabilityType type) {
    if (!framework || framework->recommendation_count >= MAX_RECOMMENDATIONS) return;
    
    Recommendation *rec = &framework->recommendations[framework->recommendation_count];
    rec->vuln_type = type;
    
    switch (type) {
        case VULN_BUFFER_OVERFLOW:
            strncpy(rec->recovery_action, 
                   "1. Terminate affected process\n"
                   "2. Clear corrupted memory regions\n"
                   "3. Restart affected service with safe parameters\n"
                   "4. Review and patch vulnerable code",
                   MAX_ALERT_SIZE - 1);
            strncpy(rec->prevention_measure,
                   "1. Enable stack canaries (-fstack-protector)\n"
                   "2. Enable ASLR (Address Space Layout Randomization)\n"
                   "3. Enable NX bit (No Execute)\n"
                   "4. Use bounds checking libraries\n"
                   "5. Code review and static analysis\n"
                   "6. Regular security updates",
                   MAX_ALERT_SIZE - 1);
            rec->priority = 1;
            break;
            
        case VULN_BACKDOOR:
            strncpy(rec->recovery_action,
                   "1. Isolate affected system from network\n"
                   "2. Kill suspicious process (kill -9 <PID>)\n"
                   "3. Block suspicious IPs and ports (iptables/firewall)\n"
                   "4. Scan for remaining backdoor files\n"
                   "5. Restore from clean backup if compromised\n"
                   "6. Change all passwords and keys",
                   MAX_ALERT_SIZE - 1);
            strncpy(rec->prevention_measure,
                   "1. Use process monitoring tools (ps, top, htop)\n"
                   "2. Monitor network connections (netstat, ss)\n"
                   "3. Install and configure IDS/IPS\n"
                   "4. Regular system scans with antivirus/rootkit scanners\n"
                   "5. Limit network access with firewalls\n"
                   "6. Enable file integrity monitoring (AIDE, Tripwire)\n"
                   "7. Implement least privilege access",
                   MAX_ALERT_SIZE - 1);
            rec->priority = 1;
            break;
            
        case VULN_CACHE_POISONING:
            strncpy(rec->recovery_action,
                   "1. Flush DNS cache (sudo systemd-resolve --flush-caches)\n"
                   "2. Flush ARP cache (arp -d or ip -s -s neigh flush all)\n"
                   "3. Verify DNS records with authoritative servers\n"
                   "4. Update DNS resolver configuration\n"
                   "5. Check router/switch ARP tables",
                   MAX_ALERT_SIZE - 1);
            strncpy(rec->prevention_measure,
                   "1. Use DNSSEC for DNS validation\n"
                   "2. Configure DNS over TLS/HTTPS\n"
                   "3. Use static ARP entries for critical hosts\n"
                   "4. Monitor DNS/ARP cache for anomalies\n"
                   "5. Implement network segmentation\n"
                   "6. Use trusted DNS servers only\n"
                   "7. Enable ARP spoofing detection",
                   MAX_ALERT_SIZE - 1);
            rec->priority = 2;
            break;
    }
    
    framework->recommendation_count++;
}

// Display recommendations for specific vulnerability type
void display_recommendations(SecurityFramework *framework, VulnerabilityType type) {
    if (!framework) return;
    
    const char *type_names[] = {"", "Buffer Overflow", "Backdoor/Trojan", "Cache Poisoning"};
    
    printf("\n========== RECOMMENDATIONS: %s ==========\n", type_names[type]);
    
    for (int i = 0; i < framework->recommendation_count; i++) {
        if (framework->recommendations[i].vuln_type == type) {
            Recommendation *rec = &framework->recommendations[i];
            printf("\nRecovery Actions:\n%s\n", rec->recovery_action);
            printf("\nPrevention Measures:\n%s\n", rec->prevention_measure);
            break;
        }
    }
    
    printf("==========================================\n\n");
}

// Print recovery actions
void print_recovery_actions(SecurityFramework *framework, VulnerabilityType type) {
    display_recommendations(framework, type);
}

// Monitoring thread function
#ifdef _WIN32
unsigned __stdcall monitoring_thread_func(void *arg) {
#else
void* monitoring_thread_func(void *arg) {
#endif
    SecurityFramework *framework = (SecurityFramework *)arg;
    
    if (!framework) return 0;
    
    log_event(framework, "Security monitoring thread started", SEVERITY_LOW);
    
    while (framework->monitoring_active) {
        // Periodic monitoring checks would go here
        // This is a simplified version
        
        sleep(5); // Check every 5 seconds
        
        // In a real implementation, this would:
        // - Monitor process lists
        // - Check network connections
        // - Verify cache integrity
        // - Scan for anomalies
    }
    
    log_event(framework, "Security monitoring thread stopped", SEVERITY_LOW);
    return 0;
}

// Start background monitoring
void start_monitoring(SecurityFramework *framework) {
    if (!framework || framework->monitoring_active) return;
    
    framework->monitoring_active = 1;
    #ifdef _WIN32
        framework->monitoring_thread = (HANDLE)_beginthreadex(NULL, 0, monitoring_thread_func, framework, 0, NULL);
        if (framework->monitoring_thread == NULL) {
            log_event(framework, "Failed to start monitoring thread", SEVERITY_MEDIUM);
            framework->monitoring_active = 0;
        }
    #else
        if (pthread_create(&framework->monitoring_thread, NULL, monitoring_thread_func, framework) != 0) {
            log_event(framework, "Failed to start monitoring thread", SEVERITY_MEDIUM);
            framework->monitoring_active = 0;
        }
    #endif
}

// Stop background monitoring
void stop_monitoring(SecurityFramework *framework) {
    if (!framework || !framework->monitoring_active) return;
    
    framework->monitoring_active = 0;
    #ifdef _WIN32
        if (framework->monitoring_thread != NULL) {
            WaitForSingleObject(framework->monitoring_thread, INFINITE);
            CloseHandle(framework->monitoring_thread);
            framework->monitoring_thread = NULL;
        }
    #else
        pthread_join(framework->monitoring_thread, NULL);
    #endif
}

