#pragma once
#include<string>
#include<vector>
#include<fstream>  
#include<iostream>
#include<stdio.h>
#include<regex>
#include <mw_sdk.h>
#include <unordered_map>
#define ClassMgrPtr MwAppPtr->GetClassManager()

using namespace std;
class Utils {
public:
	bool copyFile(string sourcePath, string targetPath);
	void GetMatchKeys(MWint key, std::string matchKeyword, std::vector<MWint>* resultKeys, std::set<std::string> s);
	MWint GetTypeKey(MWint key);
	std::vector<std::string> stringSplit(const std::string& str, char delim);
	std::string mergeStringVector(std::vector<std::string> dp_scpe_all, std::string join);
	bool isInteger(const std::string& s);
	string filterModelicaSubsystem(string fullName,map<string,string> type2NameMap);
	string replaceKeyWord(string fullName, unordered_map<string, string> type2NameMap);
	string interceptRelativePaths(string fullPath,string split);
	string getParentName(string fullPath,string split);
	
};