#include "Object.h"

unsigned int Object::count = 0;

Object::Object() throw() { ++count; }
Object::Object(const Object& other) throw() { ++count; }
Object::~Object() throw() { --count; }
unsigned int Object::getCount() throw() { return count; }