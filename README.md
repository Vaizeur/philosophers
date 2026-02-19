*This project has been created as part of the 42 curriculum by odanyliu*

# Philosophers

## Description

The Philosophers project is an implementation of "Dining Philosophers" concurrency problem.

The goal of this project is to understand and manage thread/process synchronization, shared resources, race conditions, and deadlocks.

Philosophers sit around a table with a fork between each of them. To eat, a philosopher must take both the left and right forks. After eating, they sleep, then think. The simulation stops if:
- A philosopher dies (does not eat within `time_to_die`)
- All philosophers have eaten the required number of meals (optional argument)

---

### Mandatory Part

In the mandatory version:

- Each philosopher is represented by a **thread**
- Forks are protected using **mutexes**
- Philosopher death is detected individually by each philosopher thread based on its last meal timestamp.

### Bonus Part

In the bonus version:

- Each philosopher is represented by a **process**
- Synchronization is handled using **semaphores**
- A monitoring mechanism detects philosopher death
- The program must correctly handle process termination and cleanup

## Instructions

### Compilation Mandatory

```bash
cd philo
make
```

### Execution Mandatory

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```
---
### Compilation Bonus
```bash
cd philo_bonus
make
```

### Execution Bonus

```bash
./philo_bonus number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

## Ressources

- [Linux man page – pthread](https://man7.org/linux/man-pages/man7/pthreads.7.html)
- [Linux man page – sem_open](https://man7.org/linux/man-pages/man3/sem_open.3.html)

### YouTube
- [How to create threads in a loop](https://www.youtube.com/watch?v=xoXzp4B8aQk&list=PLfqABt5AS4FmuQf70psXrsMLEDQXNkLq2&index=5)
- [Difference between processes and threads](https://www.youtube.com/watch?v=IKG1P4rgm54&list=PLfqABt5AS4FmuQf70psXrsMLEDQXNkLq2&index=2)
- [What are Race Conditions ?](https://www.youtube.com/watch?v=FY9livorrJI&list=PLfqABt5AS4FmuQf70psXrsMLEDQXNkLq2&index=3)
- [Practical example using semaphores](https://www.youtube.com/watch?v=Q79uEdKNVGY)

### Use of AI

AI was used for:

- Understanding synchronization concepts
- Understanding how to write README file
- Debugging race conditions and deadlocks
- Reviewing edge cases and structure improvements
