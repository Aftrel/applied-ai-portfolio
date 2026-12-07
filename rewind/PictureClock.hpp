#pragma once
#include <Windows.h>
#include <mutex>
#include <string>
#include <thread>

class PictureClock {
public:
    struct State {
        double t{}, cutoff{}, origin{}, duration{60};
        int segment{}; bool earliest{};
        unsigned scene{}, branch{};
        bool active{}, reverse{};
        HWND window{};
    };
    void publish(double t, bool reverse, bool active) {
        std::lock_guard guard(lock);
        state.t=t; state.reverse=reverse; state.active=active;
        if(active)state.window=GetForegroundWindow();
    }
    void preview(double t,double origin,int segment,bool earliest) {
        std::lock_guard guard(lock); state.t=t;state.origin=origin;state.segment=segment;
        state.earliest=earliest;state.reverse=true;state.active=true;
    }
    void pictureRange(unsigned scene,unsigned branch,double first,double last) {
        std::lock_guard guard(lock);
        if(scene==state.scene && branch==state.branch){oldest=first;newest=last;}
    }
    bool available(double now,double& first){
        std::lock_guard guard(lock);
        if(oldest<0 || now-newest>.65 || newest-now>.1)return false;
        first=oldest;return true;
    }
    void setDuration(double duration) {std::lock_guard guard(lock);state.duration=duration;}
    void clear() {
        std::lock_guard guard(lock); ++state.scene;oldest=newest=-1; state.active=false; state.reverse=false;
    }
    void commit(double t) {
        std::lock_guard guard(lock); ++state.branch;newest=t; state.cutoff=t; state.t=t; state.reverse=false;
    }
    State read() {
        std::lock_guard guard(lock); return state;
    }
private:
    std::mutex lock;
    State state;
    double oldest=-1,newest=-1;
};
