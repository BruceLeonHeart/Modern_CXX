#include <iostream>
#include <string>

// 使用 class enum 来增强类型安全，并与 PlantUML 图保持一致
enum class State
{
    INIT, // 对应 [*] 初始状态
    LOADED,
    RELOAD,
    FIRING,
    FINAL // 对应 [*] 最终状态
};

// 将状态转换为字符串以便于打印输出
std::string stateToString(State state)
{
    switch (state)
    {
    case State::INIT:
        return "INIT";
    case State::LOADED:
        return "LOADED";
    case State::RELOAD:
        return "RELOAD";
    case State::FIRING:
        return "FIRING";
    case State::FINAL:
        return "FINAL";
    default:
        return "UNKNOWN";
    }
}

// 定义可以触发状态转换的事件
enum class Event
{
    MOUNT,
    FIRE,
    OUT_OF_AMMO,
    FINISH_RELOAD,
    DISMOUNT
};

// 状态机核心处理函数
// @param currentState 当前状态
// @param event 发生的事件
// @param rounds 作为上下文（Context），这里简化为弹药数
// @return 新的状态
State handleEvent(State currentState, Event event, int &rounds)
{
    std::cout << "\n[Handling Event] Current State: " << stateToString(currentState)
              << ", Rounds: " << rounds << std::endl;

    switch (currentState)
    {
    case State::INIT:
        if (event == Event::MOUNT)
        {
            std::cout << " Action: Mounting weapon. Loading 10 rounds." << std::endl;
            rounds = 10;
            return State::LOADED; // 转换到 LOADED
        }
        break;

    case State::LOADED:
        if (event == Event::FIRE && rounds > 0)
        { // 守卫 (Guard): rounds > 0
            std::cout << " Action: Firing a round." << std::endl;
            rounds--; // 转换动作 (Transition Action)
            return State::FIRING;
        }
        if (event == Event::DISMOUNT)
        {
            return State::FINAL; // 转换到 FINAL
        }
        break;

    case State::FIRING:
        if (event == Event::FIRE) {
            if (rounds > 0)
            {
                std::cout << " Action: Firing a round." << std::endl;
                rounds--;
                return State::FIRING;
            }
            else
            {
                std::cout << " Action: DO NOTHING!! [Need OUT_OF_AMMO Event]." << std::endl;
            }
        }
        else if (event == Event::OUT_OF_AMMO)
        { // 守卫 (Guard): rounds == 0
            return State::RELOAD;
        }

        else if (event == Event::DISMOUNT)
        {
            return State::FINAL;
        }
        break;

    case State::RELOAD:
        if (event == Event::FINISH_RELOAD)
        {
            std::cout << " Action: Finished reloading. 10 rounds available." << std::endl;
            rounds = 10; // treat it as callback func
            return State::LOADED;
        }
        break;

    case State::FINAL:
        std::cout << "  Machine is in final state. No more transitions." << std::endl;
        break;
    }

    // 如果没有发生转换，则保持当前状态
    std::cout << " Action: No transition for this event from this state." << std::endl;
    return currentState;
}

int main()
{
    State currentState = State::INIT;
    int rounds = 0; // 武器的上下文信息

    std::cout << "--- Weapon State Machine Simulation Start ---" << std::endl;

    // 模拟事件序列
    std::cout << " === begin === " << std::endl;
    currentState = handleEvent(currentState, Event::MOUNT, rounds);
    currentState = handleEvent(currentState, Event::FIRE, rounds);
    currentState = handleEvent(currentState, Event::FIRE, rounds);
    currentState = handleEvent(currentState, Event::FIRE, rounds);
    rounds = 0; // 模拟弹药耗尽
    std::cout << " ===  rounds == 0, but FIRE  === " << std::endl;
    currentState = handleEvent(currentState, Event::OUT_OF_AMMO, rounds);
    std::cout << " === reload === " << std::endl;
    currentState = handleEvent(currentState, Event::FINISH_RELOAD, rounds);
    currentState = handleEvent(currentState, Event::DISMOUNT, rounds);

    std::cout << "\n--- Simulation End ---" << std::endl;
    std::cout << "Final State Reached: " << stateToString(currentState) << std::endl;

    return 0;
}