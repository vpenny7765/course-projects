#include "Barista.h"
#include <iostream>
using std::cout;
using std::endl;
using std::ostream;

    Barista::Barista() {
        ID = -1;
        task_start = -1;
        task_duration = -1;
        is_busy = 0;
        free_time = 0;
    }

    Barista::Barista(int i, int b, int ts, int td, int ft) {
        ID = i;
        is_busy = b;
        task_start = ts;
        task_duration = td;
        free_time = ft;
    }

    void Barista::setID(int n) {
        ID = n;
    }

    void Barista::setBusy(int n) {
        is_busy = n;
    }

    void Barista::setStart(int n) {
        task_start = n;
    }

    void Barista::setDuration(int n) {
        task_duration = n;
    }

    void Barista::setFreeTime(int n) {
        free_time = n;
    }

    void Barista::increaseFree() {
        free_time++;
    }

    void Barista::printBarista() {
        cout << "Barista ID: " << ID << endl;
        cout << "Is Busy: " << (is_busy ? "Yes" : "No") << endl;
        cout << "Task Start Time: " << task_start << endl;
        cout << "Task Duration: " << task_duration << endl;
        cout << "Total Free Time: " << free_time << " minutes" << endl;
    }

    int Barista::getID() {
        return ID;
    }

    int Barista::getBusy() {
        return is_busy;
    }

    int Barista::getStart() {
        return task_start;
    }

    int Barista::getDuration() {
        return task_duration;
    }

    int Barista::getFreeTime() {
        return free_time;
    }

    ostream& operator<<(ostream& os, Barista b) {
        os << "Barista ID: " << b.getID() << endl;
        os << "Is Busy: " << (b.getBusy() ? "Yes" : "No") << endl;
        os << "Task Start Time: " << b.getStart() << endl;
        os << "Task Duration: " << b.getDuration() << endl;
        os << "Total Free Time: " << b.getFreeTime() << " minutes" << endl;
        return os;
    }