#pragma once 
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <chrono>

namespace godot {

using Clock = std::chrono::steady_clock; 

class Framewatch : public Node {
    GDCLASS(Framewatch, Node); 

    int64_t unsigned frame_count_ = 0; 
    Clock::time_point last_tick{}; 
    bool initialized_ = false; 

    struct Framesnapshot {
        double physics_tick = 0.0;
        double node_count = 0.0; 
        double draw_compiles = 0.0; 
    };

    Framesnapshot prev_{};
protected:
    static void _bind_methods() {};

public:
    virtual void _ready() override; 
    virtual void _process(double p_delta) override; 

}; 

}


