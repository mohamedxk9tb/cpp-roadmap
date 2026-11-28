# Task 4 - Queue System

## Goal

Build a queue system with priorities and waiting times, like a small clinic or a print shop. You will see why FIFO is about fairness, not just order.

## Steps

1. Implement a circular queue with enqueue, dequeue, front, isEmpty and isFull.
2. Store a small record per customer: name and arrival time.
3. Add a simulation loop. Customers arrive, wait, get served, and leave. Print each event.
4. Track waiting time for each customer and print the average at the end.
5. Add a priority lane. Urgent customers jump the normal line but still wait behind other urgent ones. Decide the rule and write it down in a comment.

## Check yourself

- The first customer in is the first customer served, in the normal lane.
- Filling the queue, emptying half of it, then filling it again works. This tests the wrap-around.
- The average waiting time is calculated from real numbers, not guessed.
- The queue never serves a customer who has not arrived yet.

Related note: [04 - Queues](../notes/04-queue.md). Related project: [queue-system](../projects/queue-system/).
