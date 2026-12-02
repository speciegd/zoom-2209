#include "settings.hpp"

#include <Geode/Geode.hpp>
#include <Geode/loader/SettingV3.hpp>

using namespace geode::prelude;

SettingsManager* SettingsManager::get() {
	static auto inst = new SettingsManager;
	return inst;
}

void SettingsManager::init() {
	#ifdef GEODE_IS_DESKTOP
	autoHideMenu = Mod::get()->getSettingValue<bool>("auto-hide-menu");
	listenForSettingChanges<bool>("auto-hide-menu", [this](bool enable) {
		autoHideMenu = enable;
	});

	autoShowMenu = Mod::get()->getSettingValue<bool>("auto-show-menu");
	listenForSettingChanges<bool>("auto-show-menu", [this](bool enable) {
		autoShowMenu = enable;
	});

	altDisablesZoom = Mod::get()->getSettingValue<bool>("alt-disables-zoom");
	listenForSettingChanges<bool>("alt-disables-zoom", [this](bool enable) {
		altDisablesZoom = enable;
	});

	zoomSensitivity = static_cast<float>(Mod::get()->getSettingValue<double>("zoom-sensitivity"));
	listenForSettingChanges<double>("zoom-sensitivity", [this](double sensitivity) {
		zoomSensitivity = static_cast<float>(sensitivity);
	});

	#endif // GEODE_IS_DESKTOP
}
