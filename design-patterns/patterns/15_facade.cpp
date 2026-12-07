/*!
 * \file 15_facade.cpp
 * \brief 外观模式：家庭影院一键观影（对外只暴露一个简单入口，内部协调多个子系统）
 */

#include "demos.h"

#include <iostream>
#include <string>

namespace
{

class Amplifier
{
public:
    void on() { std::cout << "    功放：开机\n"; }
    void setVolume(int volume) { std::cout << "    功放：音量设为 " << volume << "\n"; }
    void off() { std::cout << "    功放：关机\n"; }
};

class Projector
{
public:
    void on() { std::cout << "    投影仪：开机\n"; }
    void wideScreenMode() { std::cout << "    投影仪：切到宽屏模式\n"; }
    void off() { std::cout << "    投影仪：关机\n"; }
};

class Screen
{
public:
    void down() { std::cout << "    幕布：降下\n"; }
    void up() { std::cout << "    幕布：升起\n"; }
};

class Lights
{
public:
    void dim(int percent) { std::cout << "    灯光：亮度 " << percent << "%\n"; }
    void on() { std::cout << "    灯光：全亮\n"; }
};

class Player
{
public:
    void play(const std::string &movie) { std::cout << "    播放器：开始播放《" << movie << "》\n"; }
    void stop() { std::cout << "    播放器：停止\n"; }
};

// 外观：把一串子系统操作打包成两个语义化的方法
class HomeTheaterFacade
{
public:
    void watchMovie(const std::string &movie)
    {
        std::cout << "  watchMovie(\"" << movie << "\")\n";
        lights_.dim(20);
        screen_.down();
        projector_.on();
        projector_.wideScreenMode();
        amplifier_.on();
        amplifier_.setVolume(35);
        player_.play(movie);
    }

    void endMovie()
    {
        std::cout << "  endMovie()\n";
        player_.stop();
        amplifier_.off();
        projector_.off();
        screen_.up();
        lights_.on();
    }

private:
    Amplifier amplifier_;
    Projector projector_;
    Screen screen_;
    Lights lights_;
    Player player_;
};

} // namespace

void demo15_facade()
{
    std::cout << "\n[15] 外观模式 Facade —— 家庭影院一键观影\n";

    HomeTheaterFacade theater;
    theater.watchMovie("星际穿越");
    theater.endMovie();

    std::cout << "  说明：调用方只看到 watchMovie/endMovie；子系统顺序若变化，只改外观类一处。\n";
}
