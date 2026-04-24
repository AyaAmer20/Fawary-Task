#include <iostream>
#include <string>

using namespace std;

class Engine {
protected:
    int internalSpeed = 0;
public:
    virtual void start() = 0;
    virtual void stop() = 0;
    virtual void increase() { internalSpeed++; }
    virtual void decrease() { internalSpeed--; }
    virtual void adviseCurrentSpeed(int speed) = 0;
    virtual ~Engine() {} 
};
class GasEngine : public Engine {
public:
    void start() override { cout << "Gas Engine: Started." << endl; }
    void stop() override { cout << "Gas Engine: Stopped." << endl; }
    void adviseCurrentSpeed(int speed) override {} 
};

class ElectricEngine : public Engine {
public:
    void start() override { cout << "Electric Engine: Started." << endl; }
    void stop() override { cout << "Electric Engine: Stopped." << endl; }
    void adviseCurrentSpeed(int speed) override {}
};

class HybridEngine : public Engine {
private:
    GasEngine gas;
    ElectricEngine electric;
    Engine* currentMode;

public:
    HybridEngine() { currentMode = &electric; } 

    void start() override { currentMode->start(); }
    void stop() override { currentMode->stop(); }
    
    void adviseCurrentSpeed(int carSpeed) override {
        if (carSpeed < 50 && currentMode != &electric) {
            cout << "--- Switching to Electric (Speed < 50) ---" << endl;
            currentMode = &electric;
        } else if (carSpeed >= 50 && currentMode != &gas) {
            cout << "--- Switching to Gas (Speed >= 50) ---" << endl;
            currentMode = &gas;
        }
    }
};
int main() {
    GasEngine gas;
    ElectricEngine electric;
    HybridEngine hybrid;

    
    cout << "--- Testing Hybrid Car ---" << endl;
    QuantumCar myCar(&hybrid);
    myCar.start();
    myCar.accelerate();
    myCar.accelerate(); 
    myCar.accelerate();  

    myCar.brake();
    myCar.brake();
    myCar.brake(); // 0
    myCar.stop();

    cout << endl << "--- Testing Engine Replacement ---" << endl;
    
    myCar.replaceEngine(&gas);
    myCar.start();
    myCar.accelerate(); 
    myCar.brake();
    myCar.stop();

    return 0;
}