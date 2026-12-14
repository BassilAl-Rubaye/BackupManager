# BackupManager

A C++ application for creating and managing full and incremental backups using GNU tar and Amazon S3.

## Features

* Creation of full backups
* Creation of incremental backups
* Snapshot-based backup management using GNU tar
* Upload of backup archives to Amazon S3
* Restoration of previously created backups

## Technologies

* C++
* AWS SDK for C++
* Amazon S3
* GNU tar
* Git

## Project Overview

BackupManager is a C++ application designed to automate backup operations. It supports both full and incremental backups and stores backup archives in an Amazon S3 bucket.

The application also provides functionality to restore previously created backups.

## Requirements

* C++ compiler
* AWS SDK for C++
* AWS CLI
* GNU tar
* Configured AWS credentials

## Security

AWS credentials and other sensitive configuration files are not included in this repository. Users must configure their own AWS credentials before running the application.

