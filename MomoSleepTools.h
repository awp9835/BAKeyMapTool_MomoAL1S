#pragma once
#include <chrono>
#include <thread>
#include <cstdint>
#include "MomoWindowsOrLinux.h"

//Extra Timer Functions
namespace MomoSleepTools
{
	static inline int64_t GetCurrentTimeMicros()
	{
	#ifdef _WIN32
		return std::chrono::duration_cast<std::chrono::microseconds>
			(std::chrono::high_resolution_clock::now().time_since_epoch()).count();
	#else
		return std::chrono::duration_cast<std::chrono::microseconds>
			(std::chrono::steady_clock::now().time_since_epoch()).count();
	#endif
	}
	typedef bool (*SleepBreakWatcher)(void);
	static inline void SleepMicros(int64_t micros)
	{
		constexpr int64_t bound = (int64_t)3000, margin = (int64_t)2000, finalt = (int64_t)1000;
		const int64_t endat = GetCurrentTimeMicros() + micros;
		while ((micros = endat - GetCurrentTimeMicros()) > 0)
		{
			if (micros >= bound) std::this_thread::sleep_for(std::chrono::microseconds(micros - margin));
			else if (micros >= margin) std::this_thread::sleep_for(std::chrono::microseconds(finalt));
			else std::this_thread::sleep_for(std::chrono::milliseconds(0));
		}
	}
	static inline void SleepMicros(int64_t micros, SleepBreakWatcher watcher)
	{
		constexpr int64_t bound = (int64_t)2000, interval = (int64_t)1000;
		const int64_t endat = GetCurrentTimeMicros() + micros;
		while ((micros = endat - GetCurrentTimeMicros()) > 0)
		{
			if (micros >= bound) std::this_thread::sleep_for(std::chrono::microseconds(interval));
			else std::this_thread::sleep_for(std::chrono::milliseconds(0));
			if (watcher != nullptr && micros >= interval && (*watcher)()) break;
		}
	}
	static inline void SleepSignedMillis(int millis)
	{
		if (millis > 0) SleepMicros((int64_t)millis * (int64_t)1000);
		else if (millis == 0) std::this_thread::sleep_for(std::chrono::milliseconds(0));
	}
	static inline void SleepSignedMillis(int millis, SleepBreakWatcher watcher)
	{
		if (millis > 0 && watcher != nullptr) SleepMicros((int64_t)millis * (int64_t)1000, watcher);
		else if (millis > 0) SleepMicros((int64_t)millis * (int64_t)1000);
		else if (millis == 0) std::this_thread::sleep_for(std::chrono::milliseconds(0));
	}
	static inline void Win32SleepSignedMillis(int millis)
	{
		if (millis >= 0) Sleep((DWORD)millis);
	}
}