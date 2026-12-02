#include<string>
#include<iostream>
#ifndef ROLE_HPP
#define ROLE_HPP
namespace final{

    class Fighter;
    class Protector;
    class Caster;

    //uncompleted, you should add code into this class
    class Base{
        friend class Fighter;
        friend class Protector;
        friend class Caster;
    private:
        //WARNING: NO OTHER MEMBER VARIABLE IS ALLOWED TO BE ADDED HERE.
        std::string name;
        int health,attack;
        bool alive,defensive;
        //you only need to define aliveNumber here.
        static int aliveNumber;
    public:
        //WARNING: NO OTHER PUBLIC FUNCTION IS ALLOWED TO BE ADDED.
        //WARNING: THIS CLASS(Base) CAN NOT BE INSTANTIATED（实例化）.
        //WARNING: THE FUNCTION PROVIDED NEED NO MODIFICATION
        //the function you need to implement or define is as follows.
        //(1) getAliveNumber
        static int getAliveNumber(){
            return aliveNumber;
        }
        //(2) Constructor
        Base (const std::string& name, const int health, const int attack){
            this->name = name;
            this->health = health;
            this->attack = attack;
            alive = true;
            defensive = false;
            aliveNumber++;
        }
        //(3) launch_attack
        virtual void launch_attack(Base* target)=0;
        //(4) defend
        virtual void defend(bool flag)=0;
        bool isAlive(){
            return alive;
        }

        bool isDefensive(){
            return defensive;
        }
        virtual ~Base()=default;
    };

    class Fighter:public Base{
    public:
        //WARNING: NO OTHER PUBLIC FUNCTION IS ALLOWED TO BE ADDED.
        //WARNING: THE FUNCTION PROVIDED NEED NO MODIFICATION
        Fighter (const std::string& name, const int health,const int attack):Base(name,health,attack){}
        ~Fighter()=default;
        void launch_attack(Base* target);

        void defend(bool flag){
            if (flag) {
                defensive = 1;
                health += 3;
                attack += 2;
            } else {
                defensive = 0;
            }
        }
    };

    class Protector:public Base{
    public:
        //WARNING: NO OTHER PUBLIC FUNCTION IS ALLOWED TO BE ADDED.
        //WARNING: THE FUNCTION PROVIDED NEED NO MODIFICATION
        Protector (const std::string& name, const int health,const int attack):Base(name,health,attack){}
        ~Protector()=default;
        void launch_attack(Base* target);

        void defend(bool flag){
            if (flag) {
                defensive = 1;
                health += 7;
                attack += 1;
            } else {
                defensive = 0;
            }
        }
    };

    class Caster:public Base{
    public:
        //WARNING: NO OTHER PUBLIC FUNCTION IS ALLOWED TO BE ADDED.
        //WARNING: THE FUNCTION PROVIDED NEED NO MODIFICATION
        Caster (const std::string& name, const int health,const int attack):Base(name,health,attack){}

        void launch_attack(Base* target);

        void defend(bool flag){
            if (flag) {
                defensive = 1;
                health += 5;
            } else {
                defensive = 0;
            }
        }
    };

    void Fighter::launch_attack(Base *target) {
        if (defensive != 0) return;
        if (dynamic_cast<Caster*>(target)){
            if (target->defensive == 0) target->health -= 2*attack;
            else{
                int tryattack = 2*attack - target->attack;
                if (tryattack >0) target->health -= tryattack;
                health -= target->attack;
            }
            if (target->health <= 0){
                std::cout << "Caster "+target->name+" is killed\n";
                aliveNumber--;
                target->alive = false;
            }
            if (health <= 0){
                std::cout << "Fighter "+name+" is killed\n";
                aliveNumber--;
                alive = false;
            }
        }
        else{
            if (target->defensive == 0) target->health -= attack;
            else{
                int tryattack = attack - target->attack;
                if (tryattack >0) target->health -= tryattack;
                health -= target->attack;
            }
            if (target->health <= 0){
                if (dynamic_cast<Fighter*>(target)) std::cout << "Fighter ";
                else std::cout << "Protector ";
                std::cout << target->name+" is killed\n";
                aliveNumber--;
                target->alive = false;
            }
            if (health <= 0){
                std::cout << "Fighter "+name+" is killed\n";
                aliveNumber--;
                alive = false;
            }
        }
    }

    void Protector::launch_attack(Base *target) {
        if (defensive != 0) return;
        if (dynamic_cast<Fighter*>(target)){
            if (target->defensive == 0) target->health -= 2*attack;
            else{
                int tryattack = 2*attack - target->attack;
                if (tryattack >0) target->health -= tryattack;
                health -= target->attack;
            }
            if (target->health <= 0){
                std::cout << "Fighter "+target->name+" is killed\n";
                aliveNumber--;
                target->alive = false;
            }
            if (health <= 0){
                std::cout << "Protector "+name+" is killed\n";
                aliveNumber--;
                alive = false;
            }
        }
        else{
            if (target->defensive == 0) target->health -= attack;
            else{
                int tryattack = attack - target->attack;
                if (tryattack >0) target->health -= tryattack;
                health -= target->attack;
            }
            if (target->health <= 0){
                if (dynamic_cast<Protector*>(target)) std::cout << "Protector ";
                else std::cout << "Caster ";
                std::cout << target->name+" is killed\n";
                aliveNumber--;
                target->alive = false;
            }
            if (health <= 0){
                std::cout << "Protector "+name+" is killed\n";
                aliveNumber--;
                alive = false;
            }
        }
    }

    void Caster::launch_attack(Base *target) {
        if (defensive != 0) return;
        if (dynamic_cast<Protector*>(target)){
            if (target->defensive == 0) target->health -= 2*attack;
            else{
                int tryattack = 2*attack - target->attack;
                if (tryattack >0) target->health -= tryattack;
            }
            if (target->health <= 0){
                std::cout << "Protector "+target->name+" is killed\n";
                aliveNumber--;
                target->alive = false;
            }
        }
        else{
            if (target->defensive == 0) target->health -= attack;
            else{
                int tryattack = attack - target->attack;
                if (tryattack >0) target->health -= tryattack;
            }
            if (target->health <= 0){
                if (dynamic_cast<Caster*>(target)) std::cout << "Caster ";
                else std::cout << "Fighter ";
                std::cout << target->name+" is killed\n";
                aliveNumber--;
                target->alive = false;
            }
        }
    }
    int Base::aliveNumber = 0;
}
#endif //ROLE_HPP