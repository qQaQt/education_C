#include <iostream>

class Entity_v1{
    public:
    virtual void test()
    {
        std::cout << "Entity_v1::test\n";
    };
};

class Entity_v2{
    public:
    virtual void test()
    {
        std::cout << "Entity_v2::test\n";
    };
};


class Adapter_v1 : public Entity_v1{
    public:
        virtual void test_v1() {
            Entity_v1::test();
        }
        void test() override {
            test_v1(); // into test_v1()
        }
};

class Adapter_v2 : public Entity_v2{
    public:
        virtual void test_v2() {
            Entity_v2::test();
        }
        void test() override {
            test_v2(); // into test_v1()
        }
};


class Client : public Adapter_v1, public Adapter_v2 {
    public:
        void test_v1() override {
        std::cout << "Client realise Entity_v1::test()\n";
    }

    void test_v2() override {
        std::cout << "Client realise Entity_v2::test()\n";
    }

};


int main() {
    Client c;

    Entity_v1* e1 = &c;
    Entity_v2* e2 = &c;

    e1->test(); 
    e2->test(); 
}