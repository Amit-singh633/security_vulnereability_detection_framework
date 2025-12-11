#include "os_security_framework.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void print_menu() {
    printf("\n========== OS SECURITY FRAMEWORK ==========\n");
    printf("1. Simulate Buffer Overflow Attack\n");
    printf("2. Simulate Backdoor/Trojan Attack\n");
    printf("3. Simulate Cache Poisoning Attack\n");
    printf("4. Run All Attack Simulations\n");
    printf("5. Display All Security Alerts\n");
    printf("6. Display Recommendations by Type\n");
    printf("7. Start Continuous Monitoring\n");
    printf("8. Stop Continuous Monitoring\n");
    printf("9. Show System Protection Status\n");
    printf("0. Exit\n");
    printf("==========================================\n");
    printf("Select an option: ");
}

void show_protection_status() {
    BufferOverflowDetector detector;
    init_buffer_overflow_detector(&detector);
    
    printf("\n========== SYSTEM PROTECTION STATUS ==========\n");
    printf("Stack Canary: %s\n", detector.stack_canary_enabled ? "ENABLED" : "DISABLED");
    printf("ASLR (Address Space Layout Randomization): %s\n", 
           detector.aslr_enabled ? "ENABLED" : "DISABLED");
    printf("NX Bit (No Execute): %s\n", 
           detector.nx_bit_enabled ? "ENABLED" : "DISABLED");
    printf("===============================================\n\n");
    
    if (!detector.stack_canary_enabled || !detector.aslr_enabled || !detector.nx_bit_enabled) {
        printf("WARNING: Some security protections are disabled!\n");
        printf("Recommend enabling all protections for better security.\n\n");
    }
}

int main(int argc, char *argv[]) {
    SecurityFramework framework;
    BufferOverflowDetector buf_detector;
    BackdoorDetector backdoor_detector;
    CachePoisoningDetector cache_detector;
    
    // Initialize framework
    init_framework(&framework);
    
    // Initialize detectors
    init_buffer_overflow_detector(&buf_detector);
    init_backdoor_detector(&backdoor_detector);
    init_cache_poisoning_detector(&cache_detector);
    
    printf("OS Security Framework v1.0\n");
    printf("Detecting and mitigating OS security vulnerabilities\n");
    printf("Logging to: security_framework.log\n\n");
    
    int choice;
    int running = 1;
    
    // Check for command line arguments for automated testing
    if (argc > 1) {
        if (strcmp(argv[1], "--test-all") == 0) {
            printf("Running automated test suite...\n\n");
            
            // Test buffer overflow
            printf(">>> Testing Buffer Overflow Detection\n");
            simulate_buffer_overflow(&framework, &buf_detector);
            sleep(1);
            
            // Test backdoor
            printf("\n>>> Testing Backdoor Detection\n");
            simulate_backdoor(&framework, &backdoor_detector);
            sleep(1);
            
            // Test cache poisoning
            printf("\n>>> Testing Cache Poisoning Detection\n");
            simulate_cache_poisoning(&framework, &cache_detector);
            sleep(1);
            
            // Display all alerts
            printf("\n>>> Displaying All Alerts\n");
            display_alerts(&framework);
            
            // Display recommendations
            printf("\n>>> Displaying Recommendations\n");
            display_recommendations(&framework, VULN_BUFFER_OVERFLOW);
            display_recommendations(&framework, VULN_BACKDOOR);
            display_recommendations(&framework, VULN_CACHE_POISONING);
            
            cleanup_framework(&framework);
            return 0;
        }
    }
    
    // Interactive menu
    while (running) {
        print_menu();
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n'); // Clear input buffer
            continue;
        }
        
        switch (choice) {
            case 1:
                printf("\n>>> Simulating Buffer Overflow Attack\n");
                simulate_buffer_overflow(&framework, &buf_detector);
                break;
                
            case 2:
                printf("\n>>> Simulating Backdoor/Trojan Attack\n");
                simulate_backdoor(&framework, &backdoor_detector);
                break;
                
            case 3:
                printf("\n>>> Simulating Cache Poisoning Attack\n");
                simulate_cache_poisoning(&framework, &cache_detector);
                break;
                
            case 4:
                printf("\n>>> Running All Attack Simulations\n");
                printf("\n--- Buffer Overflow ---\n");
                simulate_buffer_overflow(&framework, &buf_detector);
                sleep(1);
                
                printf("\n--- Backdoor/Trojan ---\n");
                simulate_backdoor(&framework, &backdoor_detector);
                sleep(1);
                
                printf("\n--- Cache Poisoning ---\n");
                simulate_cache_poisoning(&framework, &cache_detector);
                sleep(1);
                break;
                
            case 5:
                display_alerts(&framework);
                break;
                
            case 6:
                printf("\nSelect vulnerability type:\n");
                printf("1. Buffer Overflow\n");
                printf("2. Backdoor/Trojan\n");
                printf("3. Cache Poisoning\n");
                printf("Choice: ");
                
                int vuln_choice;
                if (scanf("%d", &vuln_choice) == 1) {
                    if (vuln_choice >= 1 && vuln_choice <= 3) {
                        display_recommendations(&framework, (VulnerabilityType)vuln_choice);
                    } else {
                        printf("Invalid choice.\n");
                    }
                }
                break;
                
            case 7:
                if (!framework.monitoring_active) {
                    start_monitoring(&framework);
                    printf("Continuous monitoring started.\n");
                } else {
                    printf("Monitoring is already active.\n");
                }
                break;
                
            case 8:
                if (framework.monitoring_active) {
                    stop_monitoring(&framework);
                    printf("Continuous monitoring stopped.\n");
                } else {
                    printf("Monitoring is not active.\n");
                }
                break;
                
            case 9:
                show_protection_status();
                break;
                
            case 0:
                running = 0;
                printf("Shutting down framework...\n");
                break;
                
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    }
    
    // Cleanup
    cleanup_framework(&framework);
    
    printf("Framework shutdown complete.\n");
    return 0;
}

