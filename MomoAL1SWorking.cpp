#include "AL1SKei.h"
#include "MomoSleepTools.h"
#include "MomoConsoleUp.h"

using namespace MomoSleepTools;
namespace MomoAL1S_Menu
{
	extern AL1SKei* UniqueAL1SKei;
	extern const int DEFAULT_HOTKEY_STOP;
	constexpr int LongPressMillis = 800;
	constexpr int LongPressDetectInterval = 10;
	constexpr int WorkingDetectIntervalMicros = 3000; //more than 2200 to alleviate CPU load
		
	void MomoAL1SKeyMapsWorking(int stopkey)
	{
		if(stopkey == 0) stopkey = VK_END;
		int endcnt = 0;
		while(endcnt * LongPressDetectInterval < LongPressMillis)
		{
			while(GetAsyncKeyState(stopkey) >= 0)
			{
				int64_t micros = GetCurrentTimeMicros();
				bool notbreak = UniqueAL1SKei->whileLoopBody();
				/*delta*/ micros = GetCurrentTimeMicros() - micros;
				if (micros < (int64_t)WorkingDetectIntervalMicros) //Alleviate CPU load
				{
					SleepMicros((int64_t)WorkingDetectIntervalMicros - micros);
				}
				if (!notbreak) break;
			}
			SleepSignedMillis(LongPressDetectInterval);
			endcnt = (GetAsyncKeyState(stopkey) < 0) ? endcnt + 1 : 0 ;
		}
	}
};

