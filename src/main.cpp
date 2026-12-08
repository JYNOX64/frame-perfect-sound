#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

class $modify(FPPlayerObject, PlayerObject) {
	struct Fields {
		bool wasOnGround = false;
		int stepsSinceLanding = 9999;
	};

	void update(float dt) {
		PlayerObject::update(dt);

		auto f = m_fields.self();
		if (m_isOnGround) {
			if (!f->wasOnGround) f->stepsSinceLanding = 0;
			else if (f->stepsSinceLanding < 9999) f->stepsSinceLanding++;
		} else {
			f->stepsSinceLanding = 9999;
		}
		f->wasOnGround = m_isOnGround;
	}

	bool pushButton(PlayerButton btn) {
		bool res = PlayerObject::pushButton(btn);

		if (!Mod::get()->getSettingValue<bool>("enabled")) return res;

		auto pl = PlayLayer::get();
		if (!pl || (this != pl->m_player1 && this != pl->m_player2)) return res;
		if (btn != PlayerButton::Jump) return res;

		auto f = m_fields.self();
		int tolerance = static_cast<int>(Mod::get()->getSettingValue<int64_t>("tolerance"));

		// Click justo al aterrizar = frame perfect
		if (m_isOnGround && f->stepsSinceLanding <= tolerance) {
			float volume = static_cast<float>(Mod::get()->getSettingValue<double>("volume"));
			FMODAudioEngine::sharedEngine()->playEffect("fp.wav"_spr, 1.f, 1.f, volume);
		}

		return res;
	}
};
