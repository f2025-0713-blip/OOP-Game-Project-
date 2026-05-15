=========================================
  Game Name : TimeWarp Math
  Course    : Object Oriented Programming (CSC-213)
  Instructor: Huda Sarfraz
  Student   : Amna Bibi
  Roll No   : F2025-0713
=========================================

PURPOSE OF FILE
---------------
main.cpp
  Contains the complete TimeWarp Math game in a single file.
  Your time machine is stuck in the year 1800. Solve math
  questions to generate fuel and jump forward through time.
  Reach the year 2024 to win!

  The file contains the following classes:

  Game (Base Class)
    - Abstract base class provided by the instructor
    - Contains pure virtual function play()
    - All game classes must inherit from this

  FuelGauge (Composition Class)
    - Tracks the time machine fuel from 0 to 100
    - Drains when player answers wrong
    - Refuels when player answers correctly
    - Displays a visual ASCII fuel bar e.g. [######....] 60%

  TimeWarpMath (Derived Class)
    - Inherits from Game base class
    - Overrides play() function (Polymorphism)
    - Contains FuelGauge object (Composition)
    - Generates random math questions (easy, medium, hard)
    - Difficulty increases as player gets closer to year 2024
    - Saves high score to timewarp_scores.txt (File Handling)

HOW TO COMPILE
--------------
  g++ main.cpp -o TimeWarpMath

HOW TO RUN
----------
  Windows : TimeWarpMath.exe
  Linux   : ./TimeWarpMath

HOW TO PLAY
-----------
  - You start in the year 1800 with 100% fuel
  - Solve math questions to jump forward in time
  - Correct answer = jump forward + gain fuel
  - Wrong answer   = drift backward + lose fuel
  - Fuel hits 0    = Game Over
  - Reach year 2024 = YOU WIN!

OOP CONCEPTS DEMONSTRATED
--------------------------
  Concept          Where Used
  -------          ----------
  Inheritance    : TimeWarpMath derives from Game base class
  Polymorphism   : play() is called via Game* pointer in main()
  Composition    : FuelGauge object lives inside TimeWarpMath
  Encapsulation  : All private data with public interface only
  Abstraction    : Pure virtual play() in Game hides complexity
  File Handling  : High score saved to timewarp_scores.txt

CLO COVERAGE
------------
  CLO1 : Demonstrates understanding of OOP benefits through
         clean class design and separation of responsibilities
  CLO2 : Designed OOP solution with multiple interacting objects
         (Game, FuelGauge, TimeWarpMath)
  CLO3 : Implemented, tested and debugged in C++ with proper
         use of inheritance, polymorphism and file handling

AI DISCLOSURE
-------------
  Game concept and class structure designed with assistance
  from Claude AI (claude.ai). All code was reviewed,
  understood and can be defended by the student.

=========================================