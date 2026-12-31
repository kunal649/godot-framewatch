#pragma once 
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>


namespace godot {

class Framewatch : public Node {
    GDCLASS(Framewatch, Node); 

    int64_t frame_count_ = 0; 
protected:
    static void _bind_methods() {};

public:
    virtual void _ready() override; 
    virtual void _process(double p_delta) override; 
}; 

}


