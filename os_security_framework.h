#ifndef OS_SECURITY_FRAMEWORK_H
#define OS_SECURITY_FRAMEWORK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#include <signal.h>

#ifdef _WIN32
    // Windows includes
    #include <windows.h>
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #include <process.h>
    #define sleep(x) Sleep((x) * 1000)
    #define pid_t DWORD
#else
    // Unix/Linux includes
    #include <unistd.h>
    #include <sys/types.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <pthread.h>
#endif

#define MAX_ALERT_SIZE 512
#define MAX_LOG_SIZE 1024
#define MAX_RECOMMENDATIONS 10
#define MAX_PROCESSES 256

// Alert severity levels
typedef enum {
    SEVERITY_LOW = 1,
    SEVERITY_MEDIUM = 2,
    SEVERITY_HIGH = 3,
    SEVERITY_CRITICAL = 4
} SeverityLevel;

// Vulnerability types
typedef enum {
    VULN_BUFFER_OVERFLOW = 1,
    VULN_BACKDOOR = 2,
    VULN_CACHE_POISONING = 3
} VulnerabilityType;

// Alert structure
typedef struct {
    VulnerabilityType vuln_type;
    SeverityLevel severity;
    time_t timestamp;
    char description[MAX_ALERT_SIZE];
    char affected_resource[MAX_ALERT_SIZE];
    int detected;  // 1 if detected, 0 if simulated
} SecurityAlert;

// Recommendation structure
typedef struct {
    VulnerabilityType vuln_type;
    char recovery_action[MAX_ALERT_SIZE];
    char prevention_measure[MAX_ALERT_SIZE];
    int priority;
} Recommendation;

// Buffer overflow detection structure
typedef struct {
    size_t buffer_size;
    size_t write_size;
    void *buffer_ptr;
    int stack_canary_enabled;
    int aslr_enabled;
    int nx_bit_enabled;
} BufferOverflowDetector;

// Backdoor detection structure
typedef struct {
    pid_t suspicious_pid;
    char process_name[256];
    char suspicious_port[16];
    char suspicious_ip[64];
    int hidden_process;
    int unusual_network_activity;
} BackdoorDetector;

// Cache poisoning detection structure
typedef struct {
    char poisoned_domain[256];
    char malicious_ip[64];
    int dns_cache_poisoned;
    int arp_cache_poisoned;
    time_t poisoning_time;
} CachePoisoningDetector;

// Framework state
typedef struct {
    SecurityAlert alerts[100];
    Recommendation recommendations[MAX_RECOMMENDATIONS];
    int alert_count;
    int recommendation_count;
    int monitoring_active;
    #ifdef _WIN32
        HANDLE monitoring_thread;
    #else
        pthread_t monitoring_thread;
    #endif
    FILE *log_file;
} SecurityFramework;

// Function prototypes
void init_framework(SecurityFramework *framework);
void cleanup_framework(SecurityFramework *framework);
void log_event(SecurityFramework *framework, const char *event, SeverityLevel severity);

// Buffer overflow functions
void init_buffer_overflow_detector(BufferOverflowDetector *detector);
int detect_buffer_overflow(BufferOverflowDetector *detector, size_t write_size, size_t buffer_size);
void simulate_buffer_overflow(SecurityFramework *framework, BufferOverflowDetector *detector);
void handle_buffer_overflow(SecurityFramework *framework, BufferOverflowDetector *detector);

// Backdoor detection functions
void init_backdoor_detector(BackdoorDetector *detector);
int detect_backdoor(SecurityFramework *framework, BackdoorDetector *detector);
void simulate_backdoor(SecurityFramework *framework, BackdoorDetector *detector);
void handle_backdoor(SecurityFramework *framework, BackdoorDetector *detector);

// Cache poisoning functions
void init_cache_poisoning_detector(CachePoisoningDetector *detector);
int detect_cache_poisoning(SecurityFramework *framework, CachePoisoningDetector *detector);
void simulate_cache_poisoning(SecurityFramework *framework, CachePoisoningDetector *detector);
void handle_cache_poisoning(SecurityFramework *framework, CachePoisoningDetector *detector);

// Alert and recommendation functions
void create_alert(SecurityFramework *framework, VulnerabilityType type, SeverityLevel severity, 
                  const char *description, const char *resource, int is_detected);
void display_alerts(SecurityFramework *framework);
void generate_recommendations(SecurityFramework *framework, VulnerabilityType type);
void display_recommendations(SecurityFramework *framework, VulnerabilityType type);
void print_recovery_actions(SecurityFramework *framework, VulnerabilityType type);

// Monitoring functions
#ifdef _WIN32
unsigned __stdcall monitoring_thread_func(void *arg);
#else
void* monitoring_thread_func(void *arg);
#endif
void start_monitoring(SecurityFramework *framework);
void stop_monitoring(SecurityFramework *framework);

#endif // OS_SECURITY_FRAMEWORK_H

