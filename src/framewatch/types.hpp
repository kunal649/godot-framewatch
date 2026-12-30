#pragma once 
#include <godot-cpp/gen/include/godot_cpp/classes/node.hpp>
#include <godot-cpp/include/godot_cpp/core/class_db.hpp>


using namespace godot; 

class Framewatch : public Node {
    GDCLASS(Framewatch, Node); 

protected:
    int64_t frame_count_ = 0; 
    static void bind_methods() {}; 

public:
    virtual void _ready() override; 
    virtual void _process(double p_delta) override; 
}; 