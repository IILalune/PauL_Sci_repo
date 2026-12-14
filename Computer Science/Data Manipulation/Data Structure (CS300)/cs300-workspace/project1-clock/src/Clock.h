

#ifndef CLOCK_H
#define CLOCK_H

class Clock {
    public:
   
    // Constructors
    Clock();
    Clock(int setHour, int setMin);

    // Access Methods
    int getHour() const;
    int getMin() const;
    void getTime();
    
    // Methods
    void increment(int minutes);
    void setTime(int newHour, int newMin);

    private: 
    // Field
    int hour;
    int minute;
};


#endif
