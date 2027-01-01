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

    Performance *perf = Performance::get_singleton(); 
    if (perf == nullptr){
        return; 
    }

    Framesnapshot current; 
    current.physics_tick = perf->get_monitor(Performance::TIME_PHYSICS_PROCESS) * 1000.0; 
    current.node_count = perf->get_monitor(Performance::OBJECT_NODE_COUNT); 
    current.draw_compiles = perf->get_monitor(Performance::PIPELINE_COMPILATIONS_DRAW);

    if (!initialized_) {
        prev_ = current; 
        last_tick = now; 
        initialized_ = true; 
        return; 
    }

    const double delta_nodes = current.node_count - prev_.node_count; 
    const double delta_draw_compiles = current.draw_compiles - prev_.draw_compiles; 

    const double frame_ms = std::chrono::duration<double, std::milli>(now - last_tick).count();
    last_tick = now;
    prev_ = current; 

    /* for 60fps device 1 frame = 1/60 * 1000 = 16.6 ms
    if frame taking 20ms => 1000/20 = 50fps, uhm! still ohk.
    currently ive considered budget to be 33.2ms which is twice the time taken by single frame in 60fps device */
    if (frame_ms > 33.3) {
        UtilityFunctions::print(
        "HITCH | frame_ms=", frame_ms,
        " physics_ms=", current.physics_tick,
        " delta_nodes=", delta_nodes,
        " delta_draw_compiles=", delta_draw_compiles
        );
    }
    
    ++frametick_per_sec; 
};
