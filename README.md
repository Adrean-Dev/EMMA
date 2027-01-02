# EMMA
Engine of Minimal Modules &amp; Abstractions.

### 🤔 What is EMMA?
EMMA is a type of engine for video game development, including a lot of libraries within it.

The engine have libraries and files that represents each one a major system.

**Here is the list of the libraries in EMMA:**
- Logger
- MECA
- Pokit

### ⭐ What is the purpose of EMMA?
EMMA is designed to be an easy-to-use and light engine for c++.

---
## Modules
### 🐞 Logger
**Something in your code it's not working and you don't know why?**

Logger will give you a helping hand! and you are going to know at any moment what's going on in your c++ programs without a debugger.

This is a simple header-only library that helps you with the debugging.

#### How you use it?
At the moment, Logger gives you the option to output important information through the terminal and to benchmark your code.

First you have `Logger`, our signature dish! and it serves for outputting info:
```cpp
Logger(LOGGER_INFO, "MAIN", "Hello world!");
```
This outputs something like this:
```
[INFO]: {MAIN} Hello world! 
```
> As you can see, the 'MAIN' part is only a name for your current execution flow; you can name it anything you want.

For `Logger` there are four flags that you can use to categorize the output:
- `LOGGER_INFO`: Used to provide general information.
- `LOGGER_WARNING`: Used to provide information of something that could create glitches.
- `LOGGER_ERROR`: Used to provide information of something that could create bugs.
- `LOGGER_FATAL`: Used to provide information of something that could/will crash the program.

Now that we have a little bit more confidence, we can start using the Logger features for time!

`TimeShot` is used to mark a precise moment in time during the execution of your code:
```cpp
auto start = TimeShot();

int x = 99;
int y = 1;
int z = x+y

auto end = TimeShot();
```
> `start` and `end` now have the timestamps of our tiny operation!

Alright, what else? Well, we can get the amount of time passed from `start` to `end`:
```cpp
auto duration = elapsed_time(start, end, LOGGER_SECONDS);
Logger(LOGGER_INFO, "SUM", duration); //Now you can print out the duration of your program!
```
> [!NOTE]
> You could format `duration` as `LOGGER_SECONDS`, `LOGGER_MILLI_SECONDS` or `LOGGER_MICRO_SECONDS`.

### 🧍 MECA
**Are you tired of always having a lot of entities that your game cannot handle?**

MECA (better known as MacMa's Entity Component Architecture :P) will make creating entities fun again! giving you a lot of customizations and optimizations.

This is a header-only library that uses concepts from the Entity Component System, Sparse sets, and so on. These fundamentals gives MECA a solid performance in high number and complexity of entities, but also making it easy to use.

#### How you use it?
We can split the MECA features in two major groups: Entity and Components functions. The entities are just plain identifiers, without any functionality; the components are data that can be linked to an entity's identifier, and operations could be done with the components.

For entities, we only have two functions: `create_entity` and `reset_entity`.
```cpp
meca::entityID player = meca::create_entity();
meca::reset_entity(player);
```
> The previous code creates a new entity and stores its id in `player`. Next, the player entity is reset.

As you can see, `create_entity` needs no arguments and returns an unique entity id. And `reset_entity` receives an entity id as argument; it deletes all the components associated with the entity and returns nothing.

At the moment, our tiny program doesn't do anything at all, so let's do something more useful! For that, we need to know the components functions.

First, we need to create a struct with the data that will hold our component.
```cpp
struct Position {
   int x = 0;
   int y = 0;
};
```
Now, we can create our first component type using `create_component`; we are going to add this component to the player entity we created before.
```cpp
meca::create_component<Position>(player, {100,200});
```
We can preallocate some memory for our component types using `reserve_components` (only use it before creating any component of that type).
```cpp
meca::reserve_components<Position>(10, {0, 0}); // The first parameter is the amount of components to preallocate
```
We created a component, but now we want to do stuff with it! Let's use `get_component`, I promise its straightforward.
```cpp
meca::get_component<Position>(player).x = 750;
```
> It's important to note that `get_component` returns a reference to the component, so you can actually modify and use your components as you like!

If you are liking the way you can access specific components then you are going to love the way you can iterate through your components, for really implement your own systems (as the 'S' in ECS stands for).

First, we have `component_iterator`, that returns a vector that references to the actual components of one type; so you can use a loop to operate with all the components!
```cpp
for(Position &pos : meca::component_iterator<Position>()) {
   pos.x++;
   pos.y++;
}
```

Right now, I want you to fully focus in this feature, `filter_for`. Like the name says, it's some type of for loop, but created specifically to use only the components you truly need. Let me show you an example to explain myself.
```cpp
filter_for<Position, Health>(
   AND_Included,
   [](Position &pos, Health &hp) {
      Logger(LOGGER_INFO, MECA_SYS, "This character has a position of ("<<pos.x<<", "<<pos.y<<") and "<<hp.value<<" of HP.");
   }
);
```
> The code that was written serves to log the data from entities that have BOTH position AND health; including other components.

The first parameter is the filter, that represents logic gates. Unfortunately, at the moment there is only two type of filters: `AND_Excluded` and `AND_Included`. As previously stated, the AND means that the `filter_for` will iterate through all the entities that have both components and also other components (if you use the `AND_Included`).

Well well... the last thing that we are going to cover is `delete_component`; and it deletes a component from an entity.
```cpp
meca::delete_component<Position>(player);
```

### 🧰 Pokit
**Don't you see yourself reinventing the wheel every time you want to develop your own projects?**

Pokit gives you a handful amount of tools for developing games!
