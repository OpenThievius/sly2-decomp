struct Quad { int first; int second; int third; int fourth; };
extern "C" void _alalcInit(Quad *quad, int value, int other) {
 quad->first = value;
 quad->third = value;
 quad->second = other;
 quad->fourth = value;
}
