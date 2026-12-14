#include "BackupManager.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <vector>
#include <filesystem>
#include <aws/core/Aws.h>
#include <aws/s3/S3Client.h>
#include <aws/s3/model/PutObjectRequest.h>
#include <aws/core/utils/memory/stl/AWSStreamFwd.h>
#include <fstream>

void BackupManager::createFullBackup(){
    
    std::time_t jetzt = std::time(nullptr);
    std::tm* zeitinfo = std::localtime(&jetzt);

    std::stringstream ss;

    ss << "backups/backup_"
        << std::put_time(zeitinfo, "%Y-%m-%d_%H-%M-%S")
        << ".tar.gz";
    
    std::string archivName = ss.str();

    std::filesystem::remove(snapshotFile);

    std::string befehl = "tar --listed-incremental=" + snapshotFile + " -czf "+ archivName + " TestOrdner";

    int result = system(befehl.c_str());

    if(result == 0){
        std::cout << "Backup erstellt:\n" << archivName << std::endl;
        uploadToS3(archivName);
    }else{
        std::cout << "Fehler beim Backup!" << std::endl;
    }
}

void BackupManager::createIncrementalBackup(){
    std::time_t jetzt = std::time(nullptr);
    std::tm* zeitinfo = std::localtime(&jetzt);

    std::stringstream ss;

    ss << "backups/inc_backup_"
        <<std::put_time(zeitinfo, "%Y-%m-%d_%H-%M-%S")
        << ".tar.gz";

    std::string archivName = ss.str();

    std::string befehl = "tar --listed-incremental=" +snapshotFile 
    + " -czf " + archivName + " TestOrdner";

    int result = system(befehl.c_str());

    if(result == 0){
        std::cout << "Inkrementelles Backup erstellt:\n" << archivName << std::endl;
        uploadToS3(archivName);
    }else{
        std::cout << "Fehler beim inkrementellen Backup!" << std::endl;
    }
}

void BackupManager::createAutoBackup(){

    if(!std::filesystem::exists(snapshotFile)){
        std::cout << "Kein Snapshot gefunden -> Full Backup wird erstellt\n";
        createFullBackup();
    }else{
        std::cout << "Snapshot vorhanden -> Inkrementelles Backup wird erstellt\n";
        createIncrementalBackup();
    }
}

void BackupManager::restoreBackup(const std::string& archivName){
    if(std::filesystem::exists("restore")){
        std::filesystem::remove_all("restore");
    }
    std::filesystem::create_directory("restore");

    std::string pfad = "backups/" + archivName;

    if(!std::filesystem::exists(pfad)){
        std::cout << "Fehler: Die Backup-Datei existiert nicht!" << std::endl;
        return;
    }

    std::string befehl = "tar -xzf " + pfad + " -C restore";

    int result = system(befehl.c_str());

    if(result == 0){
        std::cout << "Restore erfolgreich!" << std::endl;
    }else{
        std::cout << "Fehler beim Restore!" << std::endl;
    }
    
}

bool BackupManager::uploadToS3(const std::string& fileName){
    Aws::SDKOptions options;
    Aws::InitAPI(options);

    {
        Aws::S3::S3Client s3Client;
        Aws::S3::Model::PutObjectRequest request;
        
        request.SetBucket(bucketName);
        request.SetKey(std::filesystem::path(fileName).filename().string());

        auto input_data = Aws::MakeShared<Aws::FStream>("UploadTag", fileName.c_str(), std::ios_base::in | std::ios_base::binary);

        request.SetBody(input_data);

        auto outcome = s3Client.PutObject(request);

        if(outcome.IsSuccess()){
            std::cout << "\nUpload erfolgreich!\n";
            Aws::ShutdownAPI(options);
            return true;
        }

        std::cout << "\nUpload fehlgeschlagen:\n";
        std::cout << outcome.GetError().GetMessage() << std::endl;
        
    }

    Aws::ShutdownAPI(options);

    return false;
}

std::string BackupManager::selectBackup(){
    std::vector<std::string> backups;

    std::cout << "\n===== Verfuegbare Backups =====\n";

    int nummer = 1;

    for(const auto& datei : std::filesystem::directory_iterator("backups")){
        if(datei.is_regular_file()){
            std::string name = datei.path().filename().string();
            
            if(name == "snapshot.snar") continue;

            backups.push_back(name);
            
            std::cout << nummer++
                        << ". "
                        << name
                        << std::endl;
        }
    }

    if(backups.empty()){
        std::cout << "\nKeine Backups gefunden!\n";
        return "";
    }

    int auswahl;

    std::cout << "\nNummer auswaehlen: ";
    std:: cin >> auswahl;

    if(auswahl < 1 || auswahl > backups.size()){
        std::cout << "Ungueltige Auswahl!\n";
        return "";
    }

    return backups[auswahl - 1];
}

void BackupManager::setBucketName(){
    std::cout << "\nAktueller Bucket: " << bucketName << std::endl;

    std::cout << "Neuen Bucketnamen eingeben: ";
    std::cin >> bucketName;

    std::cout << "Bucket wurde auf '" << bucketName << "' gesetzt.\n";
}

std::string BackupManager::getBucketName() const{
    return bucketName;
}