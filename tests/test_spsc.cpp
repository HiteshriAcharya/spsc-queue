#include <iostream>
#include <cassert>
#include <thread>
#include <string>
#include <spsc_queue_blocking.hpp>
#include <spsc_queue_atomic.hpp>

void testBlockingWithStringFIFO(){

    RingBuffer<std::string> q(10);

    std::thread producer ([&](){
        for(int i = 0; i <= 999; i++){
            q.pushWait("hello" + std::to_string(i));
        }
    });

    std::thread consumer ([&](){

        std::string data;

        for(int i = 0; i <= 999; i++){
            q.popWait(data);
            assert(data == "hello" + std::to_string(i));
        }
    });

    producer.join();
    consumer.join();
}

void testBlockingFIFO(){

    RingBuffer<int> q(10);

    std::thread producer ([&](){
        for(int i = 0; i <= 999; i++){
            q.pushWait(i);
        }
    });

    std::thread consumer ([&](){
        int data;

        for(int i = 0; i <= 999; i++){
            q.popWait(data);
            assert(data == i);
        }
    });

    producer.join();
    consumer.join();
}

void testConcurrentFIFO(){

    RingBuffer<int> q(10);

    std::thread producer([&](){
        for(int i = 0; i <= 999; i++){
            while(!q.push(i)) {}
        }
    });

    std::thread consumer([&](){
        int data;

        for(int i = 0; i <= 999; i++){
            while(!q.pop(data)) {}
            assert(data == i);
        }
    });

    producer.join();
    consumer.join();

}

void testNonBlockingFIFO(){
    AtomicRingBuffer<int> q(10);

    std::thread producer([&](){
        for(int i = 0; i < 100; i++){
            while(!q.push(i)) {}
        }
    });

    std::thread consumer([&](){

        int data;

        for(int i = 0; i < 100; i++){
            while(!q.pop(data)) {}

            assert(data == i);
        }
    });

    producer.join();
    consumer.join();
}

void testAtomicTinyCapacity(){
    AtomicRingBuffer<int> q(2);

    std::thread producer([&](){
        for(int i = 0; i < 1000; i++){
            while(!q.push(i)) {}
        }
    });

    std::thread consumer([&](){
        
        int data;
        for(int i = 0; i < 1000; i++){
            while(!q.pop(data)) {}
            assert(data == i);
        }
    });

    producer.join();
    consumer.join();
}

void testAtomicEmptyQueue(){
    AtomicRingBuffer<int> q(4);

    std::thread consumer([&](){
        int data;
        bool isSuccessPop = q.pop(data);

        assert(isSuccessPop == false);
    });

    consumer.join();
}

void testAtomicFullQueue(){
    AtomicRingBuffer<int> q(4);

    bool success1 = q.push(0);
    bool success2 = q.push(1);
    bool success3 = q.push(2);
    bool success4 = q.push(3);

    assert(success1);
    assert(success2);
    assert(success3);
    assert(!success4);
}

void testAtomicWraparound(){
    AtomicRingBuffer<int> q(4);

    bool pushSuccess1 = q.push(0);
    bool pushSuccess2 = q.push(1);
    bool pushSuccess3 = q.push(2);

    assert(pushSuccess1);
    assert(pushSuccess2);
    assert(pushSuccess3); 

    int data;

    bool popSuccess1 = q.pop(data);
    assert(popSuccess1);
    assert(data == 0);

    bool pushSuccess4 = q.push(3);
    assert(pushSuccess4);

    bool popSuccess2 = q.pop(data);
    assert(popSuccess2);
    assert(data == 1);

    bool popSuccess3 = q.pop(data);
    assert(popSuccess3);
    assert(data == 2);

    bool popSuccess4 = q.pop(data);
    assert(popSuccess4);
    assert(data == 3);

    bool popSuccess5 = q.pop(data);
    assert(!popSuccess5);
}

void testAtomicStringFIFO(){
    AtomicRingBuffer<std::string> q(10);

    std::thread producer([&](){
        for(int i = 0; i < 1000; i++){
            while(!q.push("hello" + std::to_string(i))) {}
        }
    });

    std::thread consumer([&](){
        std::string data; 

        for(int i = 0; i < 1000; i++){
            while(!q.pop(data)) {}

            assert(data == "hello" + std::to_string(i));
        }
    });

    producer.join();
    consumer.join();
}

void testAtomicStress(){
    AtomicRingBuffer<int> q(1024);

    constexpr int N = 1'000'000;

    std::thread producer([&](){
        for(int i = 0; i < N; i++){
            while(!q.push(i)) {}
        }
    });

    std::thread consumer([&](){
        int data;

        for(int i = 0; i < N; i++){
            while(!q.pop(data)) {}

            assert(data == i);
        }
    });

    producer.join();
    consumer.join();
}

int main() {

    testConcurrentFIFO();

    testBlockingFIFO();
    testBlockingWithStringFIFO();

    testNonBlockingFIFO();

    testAtomicTinyCapacity();
    testAtomicEmptyQueue();
    testAtomicFullQueue();
    testAtomicWraparound();
    testAtomicStringFIFO();
    testAtomicStress();

    std::cout << "All tests passed\n";
}