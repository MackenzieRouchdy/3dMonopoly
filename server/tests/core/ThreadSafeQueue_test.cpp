#include <UnitTest++.h>
#include "../../core/ThreadSafeQueue.hpp"
#include "../../protocol/Message.hpp"
#include "../../libs/json/json.hpp"
#include <thread>

#define NB_ITERATION 100

using json = nlohmann::json;

TEST (ThreadSafeQueue1) {
    ThreadSafeQueue q;

    json j;
    j["id"] = 0;
    j["data"] = false;
    Message m(0, "TEST", j);

    q.push(m);
    Message m1 = q.pop();

    CHECK_EQUAL(m1.clientID, 0);
    CHECK_EQUAL(m1.action, "TEST");
    CHECK_EQUAL(m1.j["id"], 0);
    CHECK_EQUAL(m1.j["data"]), false;
}

void testProducer(int id, ThreadSafeQueue& q) {
    for (int i = 0; i < NB_ITERATION; i++) {
        json j;
        j["id"] = i;
        j["data"] = false;
        
        Message m(id, "TEST", j);

        q.push(std::move(m)); 
    }
}

void test(int id, ThreadSafeQueue& q) {
    Message m;
    for (int i = id; i <= 2 * NB_ITERATION + 1; i = i + 2) {
        json j;
        j["id"] = i;
        j["data"] = false;
        m = Message(i, "TEST", j);

        q->push(&m);
    }
}

TEST(ThreadSafeQueue2) {
    ThreadSafeQueue q;
    
    std::thread t1(testProducer, 1, std::ref(q));
    std::thread t2(testProducer, 2, std::ref(q));
    
    t1.join();
    t2.join();

    int expected_id_t1 = 0;
    int expected_id_t2 = 0;
    
    for (int i = 0; i < NB_ITERATION * 2; i++) {
        Message m = q.pop();

        if (m.clientID == 1) {
            CHECK_EQUAL(m.action, "TEST");
            CHECK_EQUAL(m.j["id"], expected_id_t1);
            CHECK_EQUAL(m.j["data"], false);
            expected_id_t1++;
            
        } else if (m.clientID == 2) {
            CHECK_EQUAL(m.action, "TEST");
            CHECK_EQUAL(m.j["id"], expected_id_t2);
            CHECK_EQUAL(m.j["data"], false);
            expected_id_t2++;
        }
    }
    
    CHECK_EQUAL(expected_id_t1, 100);
    CHECK_EQUAL(expected_id_t2, 100);
}
