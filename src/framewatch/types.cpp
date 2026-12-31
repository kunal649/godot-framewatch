#include "types.hpp"
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/classes/performance.hpp>
#include <chrono>

using namespace godot; 

void Framewatch::_ready() {
    UtilityFunctions::print("FrameWatch Initialized"); 
};

void Framewatch::_process(double p_delta){
    const Clock::time_point now = Clock::now();

    Performance *Performance_ = Performance::get_singleton(); 
    if (Performance_ == nullptr){
        return; 
    }

    Framesnapshot current; 
    if (initialized_ != true) {
        prev_ = current; 
        last_tick = now; 
        initialized_ = true; 
    }

    current.physics_tick = Performance_->get_monitor(Performance::TIME_PHYSICS_PROCESS); 
    current.node_count = Performance_->get_monitor(Performance::OBJECT_NODE_COUNT); 
    current.draw_compiles = Performance_->get_monitor(Performance::PIPELINE_COMPILATIONS_DRAW);

    if (initialized_ != true) {
        prev_ = current; 
        last_tick = now; 
        initialized_ = true; 
        return; 
    }
    const double frame_ms = std::chrono::duration<double, std::milli>(now - last_tick).count();
    last_tick = now;

    if (frame_count_ % 60 == 0) {
        UtilityFunctions::print(p_delta); 
    }
    frame_count_++; 
}

/*
void Framewatch::_bind_methods(){
    ClassDB::bind_static_method("Framewatch", D_METHOD("_ready"), &Framewatch::_ready); 
    ClassDB::bind_static_method("Framewatch", D_METHOD("_process", "frame_count_"), &Framewatch::_process); 
}
*/