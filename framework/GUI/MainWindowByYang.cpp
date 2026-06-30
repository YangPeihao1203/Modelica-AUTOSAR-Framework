#include "MainWindowByYang.h"

void MainWindowByYang::test() {
	//Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
	//AUTOSARBean& autosarBean= util4ConfigXML->getAUTOSARInstance();
	
	
	AUTOSARDictionaryByYang* autosarDictioanry = new AUTOSARDictionaryByYang();
	
	autosarDictioanry->show();

	AUTOSARMappingByYang* autosarMappingByYang = new AUTOSARMappingByYang();
	autosarMappingByYang->show();


}