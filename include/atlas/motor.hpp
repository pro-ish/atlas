#include<iostream>
class   IMotor{
    public:
    virtual void setVelocity(double velocity) = 0;
    virtual void stop() = 0;
    virtual bool healthy() = 0;
    virtual double velocity() const = 0;
    virtual ~IMotor() = default;
};

class SimulatedMotor: public IMotor{
    private:
    double velocity_{0.0};
    public:
    ~SimulatedMotor() override{
    std::cout<<"SimulatedMotor is destroyed."<<std::endl;
    }
    void stop() override{
        velocity_ = 0.0;
    }
    void setVelocity(double velocity) override{
        velocity_ = velocity;
    }
    bool healthy() override{
        return true;
    }
    double velocity() const override{
        return velocity_;
    }

};

class SimulatedSlowMotor: public IMotor{
    private:
    double velocity_{0.0};
    public:
    ~SimulatedSlowMotor() override{
    std::cout<<"SimulatedSlowMotor is destroyed."<<std::endl;
    }
    void setVelocity(double velocity) override{
        velocity_ =  velocity/ 2.0;
    }
    void stop() override{
        velocity_ = 0.0;
    }
    bool healthy() override{
        return true;
    }
    double velocity() const{
        return velocity_;
    }
};