#include "types.hpp"
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot; 

void Framewatch::_ready() {
    UtilityFunctions::print("FrameWatch Initialized"); 
};

void Framewatch::_process(double p_delta){
    if (frame_count_ % 60 == 0) {
        UtilityFunctions::print(p_delta); 
    }
    frame_count_++; 
};

/*
void Framewatch::_bind_methods(){
    ClassDB::bind_static_method("Framewatch", D_METHOD("_ready"), &Framewatch::_ready); 
    ClassDB::bind_static_method("Framewatch", D_METHOD("_process", "frame_count_"), &Framewatch::_process); 
}
*/