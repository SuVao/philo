🍝 Philosophers – Dining Philosophers Problem
This project is a simulation of the classic Dining Philosophers Problem, developed as part of the 42 school curriculum. The core objective is to learn the fundamentals of concurrent programming, thread management, and synchronization using mutexes.

🧐 About the Project
In this challenge, one or more philosophers sit at a round table with a large bowl of spaghetti in the center. They alternate between three states: eating, thinking, and sleeping.

There are as many forks as there are philosophers.

To eat, a philosopher needs two forks (the one on their left and the one on their right).

If a philosopher goes too long without eating, they die of starvation.

The goal is to create an algorithm that ensures no philosopher dies, avoiding deadlocks and race conditions.

🛠️ Technologies & Concepts
Language: C (C99 standard)

Threads: Implementation using the pthread.h library.

Mutexes: Used to protect the state of the forks and shared data to prevent data races.

Memory Management: Robust allocation and deallocation to ensure zero memory leaks.

🚀 How to Run
Prerequisites
cc or gcc compiler.

pthread library (standard on Unix/Linux systems).

Compilation
In your terminal, navigate to the project folder and run:

Bash

make
Execution
The program accepts the following arguments:

Bash

./philo [number_of_philosophers] [time_to_die] [time_to_eat] [time_to_sleep] [number_of_times_each_philosopher_must_eat (optional)]
Example:

Bash

./philo 5 800 200 200
(5 philosophers, they die if they don't eat within 800ms, it takes 200ms to eat and 200ms to sleep)

📊 Technical Requirements
No Deadlocks: Philosophers must never be stuck waiting for each other indefinitely.

No Data Races: Access to shared variables is strictly controlled via mutexes.

Efficiency: The simulation must be precise and stop immediately upon the death of a philosopher.s