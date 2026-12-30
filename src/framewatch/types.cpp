#include "types.hpp"
#include <godot-cpp/gen/include/godot_cpp/variant/utility_functions.hpp>

using namespace godot; 

void Framewatch::_ready() {
    UtilityFunctions::print("FrameWatch Initialized"); 
};

void Framewatch::_process(double p_delta){
    if (frame_count_ % 60 == 0) {
        UtilityFunctions::print(&p_delta); 
    }
    frame_count_++; 
};
