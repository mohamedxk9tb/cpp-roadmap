# Queue System

A queue system built by hand in C++20, modelling a small clinic waiting line. No `std::queue` inside. It is a circular array queue, with a priority lane for urgent customers, waiting-time tracking, and a simulation loop.

## What it does

- Circular queue with enqueue, dequeue, front, isEmpty and isFull
- Urgent customers join at the front, ahead of normal customers
- Simulation loop that serves customers in order and tracks waiting time
- Average waiting time and total time at the end

## How to run

```bash
g++ -std=c++20 -Wall -Wextra -o /tmp/queue-system main.cpp
/tmp/queue-system
```

## Expected output

```text
Front is Ahmed
After urgent Lina joins, front is Lina
Serving Lina (arrived 3, waited 0 min, service 2 min)
Serving Ahmed (arrived 0, waited 2 min, service 5 min)
Serving Sara (arrived 1, waited 6 min, service 3 min)
Serving Omar (arrived 2, waited 8 min, service 4 min)
Served 4 customers.
Average wait: 4 min
Total time: 14 min
```

## How it works

The queue is a fixed array of size 10 with `frontIndex`, `rearIndex` and a `count`. Both indices wrap around with `% MAX`, so freed space at the front gets reused. The count is what tells full from empty, because `front == rear` alone is ambiguous in a circular queue.

Normal customers join at the back. Urgent customers join at the front, by moving `frontIndex` one step backwards with `(frontIndex - 1 + MAX) % MAX`. The `+ MAX` matters: plain `-1 % MAX` can stay negative in C++.

The simulation keeps a clock. Each customer waits from their arrival time until the clock reaches them, then the clock advances by their service time. The average wait is the total wait divided by the number served.

## Try it yourself

- Fill the queue, empty half of it, then fill it again, and check the wrap-around works.
- Add a second urgent customer and check urgent customers stay in arrival order among themselves.
- Change the service times and see how the average wait moves.
