#include <UnitTest++.h>

#include "../../core/ThreadSafeQueue.hpp"
#include "../../protocol/Message.hpp"
#include "../../libs/json/json.hpp"
#include <thread>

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
    CHECK_EQUAL(m1.j["data"], false);

    delete m1;
}

void test(int id, ThreadSafeQueue* q) {
    Message* m;
    for (int i = id; i < 100; i += id) {
        json j;
        j["id"] = i;
        j["data"] = false;
        m = new Message(i, "TEST", j);

        q.push(m);
    }
}

TEST (ThreadSafeQueue2) {
    ThreadSafeQueue q = new ThreadSafeQueue();

    std::thread t1(test, 1, &q);
    std::thread t2(test, 2, &q);
    t1.join();
    t2.join();

    Message m;
    int id_t1 = 1, id_t2 = 2;

    for (int i = 0; i < 200; i++) {
        m = q.pop();

        if (m.clientID == id_t1) {
            CHECK_EQUAL(m.action, "TEST");
            CHECK_EQUAL(m.j["id"], id_t1);
            CHECK_EQUAL(m.j["data"], false);
            id_t1++;
        } else if (m.clientID == id_t2) {
            CHECK_EQUAL(m.action, "TEST");
            CHECK_EQUAL(m.j["id"], id_t2);
            CHECK_EQUAL(m.j["data"], false);
            id_t2 += 2;
        }
    }

    CHECK_EQUAL(id_t1, 100);
    CHECK_EQUAL(id_t2, 100);
}
