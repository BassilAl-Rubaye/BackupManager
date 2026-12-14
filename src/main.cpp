#include "BackupManager.h"
#include <iostream>

int main(){

    BackupManager manager;

    int choice;

    do {
        std::cout << "\n======= Backup System =======\n";
        std::cout << "Aktueller Bucket: " << manager.getBucketName() << "\n\n";
        std::cout << "1. Full Backup\n";
        std::cout << "2. Incremental Backup\n";
        std::cout << "3. Auto Backup\n";
        std::cout << "4. Restore Backup\n";
        std::cout << "5. Bucket aendern\n";
        std::cout << "0. Exit\n";
        std::cout << "Auswahl: ";
        std::cin >> choice;

        switch(choice) {
            case 1:
                manager.createFullBackup();
                break;

            case 2:
                manager.createIncrementalBackup();
                break;

            case 3:
                manager.createAutoBackup();
                break;

            case 4: {
                std::string file = manager.selectBackup();
                
                if(!file.empty()){
                    manager.restoreBackup(file);
                }
                break;
            }

            case 5: 
                manager.setBucketName();
                break; 

            case 0:
                std::cout << "Beenden...\n";
                break;

            default:
                std::cout << "Ungültige Auswahl\n";
        }

    } while(choice != 0);

    return 0;
}