#pragma once

class Object {
private:
    static unsigned int count;
public:
    Object() throw();
    Object(const Object& other) throw();
    virtual ~Object() throw();
    static unsigned int getCount() throw();
};