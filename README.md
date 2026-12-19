# Philosophers

A C implementation of the **Dining Philosophers** concurrency problem, developed to explore POSIX threads, mutexes, and synchronisation.

## Problem

A group of philosophers share a table and alternate between eating, sleeping, and thinking. Each philosopher needs access to two forks to eat. If a philosopher waits too long without eating, the simulation reports starvation.

The implementation models the philosophers as concurrent threads and uses mutexes to coordinate access to shared resources and state.

## Requirements

- Linux or another POSIX-compatible environment.
- A C compiler.
- POSIX threads support (`pthread`).

## Build

The source and Makefile are inside the `philo/` directory:

```bash
cd philo
make
```

This builds the `philo` executable.

## Run

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [meals_per_philosopher]
```

All timing arguments are expressed in milliseconds. The final argument is optional and specifies how many meals each philosopher must complete before the simulation can finish.

Example:

```bash
./philo 5 800 200 200
```

This starts a simulation with five philosophers, an 800 ms starvation threshold, and 200 ms eating and sleeping durations.

## Project structure

- `philo/inc/philosophers.h`: shared structures, constants, and declarations.
- `philo/src/`: initialisation, thread routines, simulation logic, checks, synchronisation helpers, and cleanup.
- `philo/Makefile`: compilation and cleanup targets.

## Make targets

Run these commands from the `philo/` directory:

```bash
make
make clean
make fclean
make re
```

## Concepts

- POSIX thread creation and lifecycle.
- Mutex-based synchronisation.
- Shared-state protection and race-condition avoidance.
- Timing and starvation detection.
- Resource allocation and cleanup.

The goal is to coordinate the simulation correctly; this README does not claim that every possible schedule is deadlock-free or race-free. Run the project under appropriate tests and sanitizers when validating changes.
