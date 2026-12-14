#pragma once

#include <string>

class BackupManager{

    public: 
        void createAutoBackup();
        void createFullBackup();
        void createIncrementalBackup();
        void restoreBackup(const std::string& archivName);
        void setBucketName();

        std::string getBucketName() const;
        std::string selectBackup();

    private: 
        std::string snapshotFile = "backups/snapshot.snar";
        std::string bucketName = "backupprojekt-bassil";

        bool uploadToS3(const std::string& fileName);
};