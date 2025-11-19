# NUERA Web-GUI

NUERA Web-GUI is a gui package where Python is used as the web server. The web page is a static HTML page backed up by NodeJS & AngularJS.

## Repository Structure

This repository consists of three solid branches which has their distintive purposes as mentioned below

### master
This branch is used for making major releases and this branch should contain only merge commits corresponds to major releases from release branch. Any hot fixes needed should be done by forking from this branch and should be merged wback with Hot Fix version number incremented.

### develop
This branch is used by developers to fork and create individual branches for feature additions. It should be ensured that this branch is always upto-date with release branch if there are some bug fixes made in that branch. Similarly whenever there is a stable and tested version available for minor release in this branch, it should be merged with release branch.

### release
This branch is used for making bug fixes and intermediate/minor releases for testing purposes. Once the version is found stable can be pushed/merged with master branch for major release.

## Versioning policy
In order to maintain the repository clean and releases clear the below mentioned versioning methodology should followed.

### Major release - 1.0.0
Whenever, features/updates made in the develop branch till that point is getting merged to release branch it denotes a major release and the major release version number should be incremented **_(eg. 0.0.0 >> 1.0.0)_**.

### Minor release - 1.1.0
Whenever, changes/bug fixes made in the release branch is found stable after testing the minor release version should be incremented **_(eg. 1.0.0 >> 1.1.0)_** and should be merged back to the develop branch for further development forking. After such multiple merges, if it is required for a release, then it should be merged with the master branch.

### Hot fixes - 1.1.1
Whenever there is a severe bug which needs to be fixed for production, then a separate branch can be forked out of the master branch. Necessary host fixes can be made and can be merged back to the master branch after incrementing the hot fix version number **_(eg. 1.1.0 >> 1.1.1)_**. This hot fix should be incorporated into the develop branch as a part of next release.


[Click here for better understanding](https://nvie.com/posts/a-successful-git-branching-model/)

## Usage

```
python run_server.py
```
