class ISensor{
    public:
    virtual double read() = 0;
    virtual bool healthy()=0;
    virtual ~ISensor() = default;
    
};

class SimulatedDistanceSensor : public ISensor{
    public:
    double read() override{
        return 1.5;
    } 
    bool healthy() override{
        return true;
    }
};