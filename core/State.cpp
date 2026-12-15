#include "State.h"

SystemState* createState(StateType type) {
    switch (type) {
    case STATE_NORMAL:           
        return new NormalState();
    case STATE_HIGH_PERFORMANCE: 
        return new HighPerformanceState();
    case STATE_LOW_POWER:        
        return new LowPowerState();
    case STATE_SLEEP:            
        return new SleepState();
    }
    return new NormalState();
}