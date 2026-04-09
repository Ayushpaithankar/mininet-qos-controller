#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void clear_flows() {
    printf("\nClearing existing flow rules...\n");
    system("sudo ovs-ofctl -O OpenFlow13 del-flows s1");
}

void install_default_rule() {
    printf("Installing default forwarding rule...\n");
    system("sudo ovs-ofctl -O OpenFlow13 "
           "add-flow s1 \"priority=0,actions=NORMAL\"");
}

void install_high_priority() {
    printf("Installing HIGH priority for ICMP...\n");
    system("sudo ovs-ofctl -O OpenFlow13 "
           "add-flow s1 \"priority=300,icmp,actions=NORMAL\"");
}

void install_medium_priority() {
    printf("Installing MEDIUM priority for HTTP (Port 80)...\n");
    system("sudo ovs-ofctl -O OpenFlow13 "
           "add-flow s1 \"priority=200,tcp,tp_dst=80,actions=NORMAL\"");
}

void install_low_priority() {
    printf("Installing LOW priority for FTP (Port 21)...\n");
    system("sudo ovs-ofctl -O OpenFlow13 "
           "add-flow s1 \"priority=100,tcp,tp_dst=21,actions=NORMAL\"");
}

void show_flows() {
    printf("\nCurrent Flow Rules:\n");
    system("sudo ovs-ofctl -O OpenFlow13 dump-flows s1");
}
void install_arp_rule() {
    printf("Installing ARP rule...\n");
    system("sudo ovs-ofctl -O OpenFlow13 "
           "add-flow s1 \"priority=400,arp,actions=NORMAL\"");
}

int main() {
    int choice;

    while (1) {
        printf("\n====================================");
        printf("\n   SIMPLE QoS PRIORITY CONTROLLER");
        printf("\n====================================");
        printf("\n1. Clear Existing Rules");
        printf("\n2. Install Default Rule");
        printf("\n3. Install High Priority (ICMP)");
        printf("\n4. Install Medium Priority (HTTP)");
        printf("\n5. Install Low Priority (FTP)");
        printf("\n6. Show Installed Rules");
        printf("\n7. Install All QoS Rules");
        printf("\n8. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                clear_flows();
                break;
            case 2:
                install_default_rule();
                break;
            case 3:
                install_high_priority();
                break;
            case 4:
                install_medium_priority();
                break;
            case 5:
                install_low_priority();
                break;
            case 6:
                show_flows();
                break;
            case 7:
    clear_flows();
    install_arp_rule();       
    install_default_rule();
    install_high_priority();
    install_medium_priority();
    install_low_priority();
    printf("\nAll QoS rules installed successfully!\n");
    break;
            case 8:
                exit(0);
            default:
                printf("\nInvalid choice!\n");
        }
    }
    return 0;
}
