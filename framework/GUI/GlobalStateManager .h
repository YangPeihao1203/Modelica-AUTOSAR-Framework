#pragma once
#include <QObject>
// 全局状态管理类
class GlobalStateManager : public QObject {
	Q_OBJECT
public:
	static GlobalStateManager& instance() {
		static GlobalStateManager instance;
		return instance;
	}

	bool isApplyButtonMappingsEnabled() const {
		return applyButtonMappingsEnabled;
	}

signals:
	void applyButtonStateMappingsChanged(bool enabled);

public slots:
	
	void setApplyButtonMappingsEnabled(bool enabled) {
		if (applyButtonMappingsEnabled != enabled) {
			applyButtonMappingsEnabled = enabled;
			emit applyButtonStateMappingsChanged(applyButtonMappingsEnabled);
		}
	}
	

private:
	GlobalStateManager() : applyButtonMappingsEnabled(false) {}

	bool applyButtonMappingsEnabled;
};