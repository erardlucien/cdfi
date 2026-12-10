# Project's name: cdfi

**cdfi** : **c**reate missing **d**irectories and **f**iles **i**mproved version

## Description

Create empty files with thier missing directories.

## Programming language

- ***C***

## Tools

- **Cmake**
- **GCC**

## Structure

- `inc` for header's files
- `src` for source's files
  - `asserts` for asserts-functions implementation
  - `tests` for tests
  - `app` actuals implementation
    - `dir` for validation and creation of the directories
    - `files` for validation and creation of the files
    - `invalid` for all non-valid dirpaths and filepaths

## How to use

``` cdfi < <base-directories> | <subdirectories/file1> > [<base-directories2> | <subdirectories/file2>] ```

*This project will be only implemented on **linux***

**Note:** This project is only for learn-purpose. Better alternatives are already available.

