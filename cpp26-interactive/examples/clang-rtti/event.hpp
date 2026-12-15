#pragma once

struct Event {
    virtual ~Event();
};

struct Retry : Event {};
