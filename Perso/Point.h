#include <iostream>
#include <string>


namespace A
{
    class Point 
    {
        public :
                                Point   ();                           
                                Point   (const std::string& name, float x, float y);                           
                                Point   (const Point& p);  
                                
                                ~Point  ();

            const std::string&  getNAME ()const ;
            float               getX    ()const ;
            float               getY    ()const ;

        private :  
            std::string         name_;
            float               x_;
            float               y_;
    };
}
