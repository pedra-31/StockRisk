#include "Divisa.hpp"

Border::Border(uint16_t v1_id, uint16_t v2_id):
    _v1(v1_id),
    _v2(v2_id) {
}

uint16_t Border::get_v1() const {
    return _v1;
}

uint16_t Border::get_v2() const {
    return _v2;
}

bool Border::has_territory(uint16_t vertex_id) const {
    if (_v1 == vertex_id || _v2 == vertex_id) {
        return true;
    } else {
        return false;
    }
}

bool Border::has_adjacency(uint16_t id1, uint16_t id2) const {
    if ((_v1 == id1 || _v1 == id2) && (_v2 == id1 || _v2 == id2)) {
        return true;
    }
    return false;
}

void Border::info() {
    std::cout << "(" << _v1 << "---" << _v2 << ")\n";
}

bool Border::operator==(const Border& other) const {
    return _v1 == other.get_v1() && _v2 == other.get_v2();
}
