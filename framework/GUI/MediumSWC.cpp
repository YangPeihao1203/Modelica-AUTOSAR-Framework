#include "MediumSWC.h"

void MediumSWC::get_plugin_lists(std::vector<std::string>&entityFullName_list, std::vector<std::string>&rPORTFullName_list,
	std::vector<std::string>&pPORTFullName_list, std::vector<std::string>&pIDFullName_list,
	std::vector<std::string>&pIDName_list, std::vector<std::string>&iRVFullName_list,
	std::vector<std::vector<std::string>>RunnableEntity_nameConnectComClass_list_list, std::vector<std::vector<bool>>RunnableEntity_isInDirection_list_list)
{
	this->entityFullName_list = entityFullName_list;
	this->rPORTFullName_list = rPORTFullName_list;
	this->pPORTFullName_list = pPORTFullName_list;
	this->pIDFullName_list = pIDFullName_list;
	this->pIDName_list = pIDName_list;
	this->iRVFullName_list = iRVFullName_list;

	this->RunnableEntity_nameConnectComClass_list_list = RunnableEntity_nameConnectComClass_list_list;
	this->RunnableEntity_isInDirection_list_list = RunnableEntity_isInDirection_list_list;
}

std::vector<std::string> MediumSWC::get_entityFullName_list()
{
	return entityFullName_list;
}

std::vector<std::string> MediumSWC::get_rPORTFullName_list()
{
	return rPORTFullName_list;
}

std::vector<std::string> MediumSWC::get_pPORTFullName_list()
{
	return pPORTFullName_list;
}

std::vector<std::string> MediumSWC::get_pIDFullName_list()
{
	return pIDFullName_list;
}

std::vector<std::string> MediumSWC::get_pIDName_list()
{
	return pIDName_list;
}

std::vector<std::string> MediumSWC::get_iRVFullName_list()
{
	return iRVFullName_list;
}

std::vector<std::vector<std::string>> MediumSWC::get_RunnableEntity_nameConnectComClass_list_list()
{
	return RunnableEntity_nameConnectComClass_list_list;
}

std::vector<std::vector<bool>>MediumSWC::get_RunnableEntity_isInDirection_list_list()
{
	return RunnableEntity_isInDirection_list_list;
}