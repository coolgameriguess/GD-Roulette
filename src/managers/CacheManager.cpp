#include "CacheManager.hpp"

#include <Geode/loader/Log.hpp>
#include <Geode/utils/file.hpp>

CacheManager::CacheManager()
	: m_cache_filepath(geode::Mod::get()->getSaveDir() / "cache.json")
{
	// a missing or corrupted cache is fine, it gets regenerated and saved later
	m_cache = geode::utils::file::readJson(m_cache_filepath).unwrapOr(matjson::Value::object());
}

CacheManager::~CacheManager()
{
	save();
}

void CacheManager::save()
{
	if (auto res = geode::utils::file::writeString(m_cache_filepath, m_cache.dump() + '\n'); res.isErr())
		geode::log::warn("Failed to save cache: {}", res.unwrapErr());
}
