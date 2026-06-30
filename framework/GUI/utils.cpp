#include<stdio.h>
#include<iostream>
#include<regex>
#include <string>
#include <cstring>
#include <mw_sdk.h>
#include<utils.h>
#define ClassMgrPtr MwAppPtr->GetClassManager()

//要处理好ClassMgrPtr，在批量处理的例子中，是使用MwClassManager *class_mgr = MwAppPtr->GetClassManager();表示的
/*
嵌套地获得key类中，类型名中包含matchKeyword关键字的建模元素列表，并且该元素列的名称不在s集合中
MWint key:[In] 待搜索的父级模型id
std::string matchKeyword:[In] 待匹配的关键词
std::vector<MWint>* resultKeys:[In][Out] 搜索到的结果列表
std::set<std::string> s:[In] 待排除掉的模型名称，如果搜索到该set集合包含的名称，则不进行搜索，直接跳过
*/
//LookupCompAndTypeEx方法可以使用
void Utils::GetMatchKeys(MWint key, std::string matchKeyword, std::vector<MWint>* resultKeys, std::set<std::string> s) {
	/*
		MWint test_key=ClassMgrPtr->GetMoHandler()->GetKeyByTypeName("M2.Examples.autosar_swc.RunnableEntity2");
		std::string test_key_fullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(test_key);
		bool isTestModelType = ClassMgrPtr->GetMoHandler()->IsModelType(test_key);
	*/
	//std::string test_key_fullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
	std::string classNameTop = ClassMgrPtr->GetMoHandler()->GetNameProp(key);
	std::vector<MWint> vec_keys;
	bool isModelType = ClassMgrPtr->GetMoHandler()->IsModelType(key);
	if (isModelType) {
		ClassMgrPtr->GetMoHandler()->GetNestedCompKeys(key, vec_keys, true);//这里获得的是Model的列表，即可以识别package和Model
	}
	else {
		ClassMgrPtr->GetMoHandler()->GetNestedClassKeys(key, vec_keys);//这里获得的是Class的列表，即可以识别package
	}
	if (vec_keys.empty()) {
		//如果vec_keys为空，则表示该元素其实只是一个成员变量，而不是组件类。比如autosar_swc 中的r_port只是一个成员变量,我们应该想办法获得它的类型RPORT1
			//获得变量的全名
		std::string fullNameVar = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
		//我们的模型继承自M2模型库，里面有一些参数变量，需要我们根据s容器，消除其影响。
		bool flag = false;
		for (std::string sElement : s) {
			if (std::strstr(fullNameVar.c_str(), sElement.c_str()) != NULL) {
				flag = true;
				break;
			}
		}

		std::string prop = "Type";
		std::string propValueVar = ClassMgrPtr->GetMoHandler()->GetPropAsString(key, prop);
		if (propValueVar != "" && !flag) {
			//如果是非变量，可能是没有Type的，这时候就不运行了
			std::string fullClassPath;
			string modelica_prefix = "Modelica";
			string visibleElements_prefix = "VisibleElements";
			string m2_prefix = "M2";
			if (propValueVar.length() >= modelica_prefix.length() && propValueVar.substr(0, modelica_prefix.length()) == modelica_prefix) {
					fullClassPath = propValueVar;
			}
			else if(propValueVar.length() >= visibleElements_prefix.length() && propValueVar.substr(0, visibleElements_prefix.length()) == visibleElements_prefix){
				fullClassPath = "M2." + propValueVar;
			}
			else if (propValueVar.length() >= m2_prefix.length() && propValueVar.substr(0, m2_prefix.length()) == m2_prefix) {
				fullClassPath =  propValueVar;
			}
			else {
				
				std::vector<std::string> fullNameElements = stringSplit(fullNameVar, '.');
				fullNameElements.pop_back();
				fullNameElements.pop_back();
				fullNameElements.push_back(propValueVar);
				fullClassPath = mergeStringVector(fullNameElements, ".");
			//	MWint classKey = ClassMgrPtr->GetMoHandler()->GetKeyByTypeName(fullClassPath);
				
			}
			

			//MWint testKey = ClassMgrPtr->GetMoHandler()->GetKeyByTypeName("autosar_swc_Example.RunnableEntity");
			MWint classKey = ClassMgrPtr->GetMoHandler()->GetKeyByTypeName(fullClassPath);
			if (classKey != 0) {
				this->GetMatchKeys(classKey, matchKeyword, resultKeys, s);
			}
			
		}
	}
	for (auto vec_key : vec_keys) {
		std::string className = ClassMgrPtr->GetMoHandler()->GetNameProp(vec_key);
		if (s.count(className)) {
			std::cout << "不能修改的模型库" << endl;
			continue;
		}
		std::string fullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(vec_key);

		std::regex keyWordReg(".*"+matchKeyword + ".*");
		std::string prop = "Type";
		std::string propValue = ClassMgrPtr->GetMoHandler()->GetPropAsString(vec_key, prop);
		bool matchRes = std::regex_match(propValue, keyWordReg);
		if (matchRes) {
			resultKeys->push_back(vec_key);
		}
		if (vec_key != 0) {
			this->GetMatchKeys(vec_key, matchKeyword, resultKeys, s);
		}
		
	}
}
/*
输入组件元素key
输出该组件类型key
*/
MWint Utils::GetTypeKey(MWint key) {
	std::string fullNameVar = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
	std::string prop = "Type";
	std::string propValueVar = ClassMgrPtr->GetMoHandler()->GetPropAsString(key, prop);
	std::vector<std::string> fullNameElements = stringSplit(fullNameVar, '.');
	fullNameElements.pop_back();
	fullNameElements.push_back(propValueVar);
	std::string fullClassPath = mergeStringVector(fullNameElements, ".");
	MWint classKey = ClassMgrPtr->GetMoHandler()->GetKeyByTypeName(fullClassPath);
	return classKey;
}

std::vector<std::string> Utils::stringSplit(const std::string& str, char delim) {
	std::stringstream ss(str);
	std::string item;
	std::vector<std::string> elems;
	while (std::getline(ss, item, delim)) {
		if (!item.empty()) {
			elems.push_back(item);
		}
	}
	return elems;
}

std::string Utils::mergeStringVector(std::vector<std::string> dp_scpe_all, std::string join) {
	//合并vector里的内容
	std::string new_dp_scpe;
	for (int m = 0; m < dp_scpe_all.size(); m++) {
		//字符串拼接
		std::string BB1 = dp_scpe_all[m];
		new_dp_scpe = new_dp_scpe + BB1;
		if (m != dp_scpe_all.size() - 1)
		{
			new_dp_scpe = new_dp_scpe + join;
		}
	}
	return new_dp_scpe;
}
bool Utils::isInteger(const std::string & s)
{
	try {
		size_t pos = 0;
		int result = std::stoi(s, &pos);
		return pos == s.length();  // Ensure the entire string was consumed
	}
	catch (const std::invalid_argument&) {
		return false;  // Conversion failed (e.g., not an integer)
	}
	catch (const std::out_of_range&) {
		return false;  // Value is out of the range for int
	}
}
string Utils::filterModelicaSubsystem(string fullName, map<string, string> type2NameMap)
{
	size_t pos = 0;
	size_t start = 0;

	while ((pos = fullName.find('.', start)) != std::string::npos) {
		std::string segment = fullName.substr(start, pos - start);
		auto it = type2NameMap.find(segment);

		if (it != type2NameMap.end()) {
			// Replace the segment if found in the map
			fullName.replace(start, pos - start, it->second);
		}

		// Move to the next segment
		start = pos + 1;
	}

	// Check the last segment
	std::string lastSegment = fullName.substr(start);
	auto lastIt = type2NameMap.find(lastSegment);

	if (lastIt != type2NameMap.end()) {
		// Replace the last segment if found in the map
		fullName.replace(start, std::string::npos, lastIt->second);
	}

	return fullName;
}

// 比较函数，用于std::sort排序
bool compare(const std::pair<std::string, std::string>& a, const std::pair<std::string, std::string>& b) {
	return a.first.size() > b.first.size(); // 按照字符串长度由长到短排序
}
string Utils::replaceKeyWord(string fullName, unordered_map<string, string> type2NameMap)
{


	// 将map中的键值对转为vector
	std::vector<std::pair<std::string, std::string>> vec(type2NameMap.begin(), type2NameMap.end());

	// 使用std::sort对vector进行排序，使用自定义的比较函数compare
	std::sort(vec.begin(), vec.end(), compare);

	for (auto it = vec.begin(); it != vec.end(); ++it) {
		
		std::cout << "Type: " << it->first << ", Name: " << it->second << std::endl;
		size_t pos = fullName.find(it->first);
		while (pos != std::string::npos) {
			// 在 fullName 中替换 it->first 为 it->second
			fullName.replace(pos, it->first.length(), it->second);
			// 继续查找下一个位置
			pos = fullName.find(it->first, pos + it->second.length());
		}

	}
	return fullName;
}

string Utils::interceptRelativePaths(string fullPath, string split)
{

	int i = 0;
	QString q_fullPath=QString::fromStdString(fullPath);
	QString q_split = QString::fromStdString(split);
	QStringList q_paths_list=q_fullPath.split(".");
	for(QString q_path : q_paths_list) {
		i += 1;
		if (q_path == q_split) {
			QString q_res= q_paths_list.mid(i).join(".");
			return q_res.toStdString();
		}
	}
	return split;
}

string Utils::getParentName(string fullPath, string split)
{
	string temp = interceptRelativePaths(fullPath, split);
	QString qTemp = QString::fromStdString(temp);
	QString qSplit = ".";
	QString escapedSplit = QRegExp::escape(qSplit);
	QRegExp qSplitReg = QRegExp(escapedSplit);
	QStringList qTempList=qTemp.split(qSplitReg);
	qTempList.pop_back();
	qTempList.insert(0,QString::fromStdString(split));
	return qTempList.join(".").toStdString();
}




bool Utils::copyFile(string sourcePath, string targetPath) {
	std::ifstream  src(sourcePath, std::ios::binary);
	std::ofstream  dst(targetPath, std::ios::binary);
	dst << src.rdbuf();
	return true;
}

