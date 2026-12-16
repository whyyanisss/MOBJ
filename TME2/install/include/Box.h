#include <string>
#include <iosfwd>

using namespace std;

namespace tme2
{

    class Box
    {

    public:
                        Box     ();                                                        // Constructeur (Crée une box vide)
                        Box     (const string &, long x1, long y1, long x2, long y2); // Surcharge(box initialisé)
                        Box     (const Box &);
                        ~Box    ();

        string          getName() const;                                 //
        long            getX1() const;                                   //
        long            getY1() const;                                   //
        long            getX2() const;                                   //
        long            getY2() const;                                   //
        long            getWidth() const;                                //
        long            getHeight() const;                               //
        bool            isEmpty() const;                                 //
        void            makeEmpty();                                     //
        Box&            inflate(long dxy);                               //
        Box&            inflate(long dx, long dy);                       //
        Box&            inflate(long dx1, long dy1, long dx2, long dy2); //
        bool            intersect(const Box &) const;                    //
        Box             getIntersection(const Box &) const;              //
        void            print(std::ostream &) const;                     //

        // Question 4 : surcharge de and
        Box             operator&&(const Box &other) const;

        // Question 5 : API pour savoir le nb de box alloué
        static size_t   getAllocateds();

    private:
                string  name_;
                long    x1_;
                long    y1_;
                long    x2_;
                long    y2_;

        // Question 5 : var static pour compter les box alloué
        static  size_t  box_allocateds;
    };

    // Question 3 : Les fonctions inline
    inline bool     Box::isEmpty() const { return (x1_ > x2_) or (y1_ > y2_); }
    inline long     Box::getX1() const { return x1_; }
    inline long     Box::getY1() const { return y1_; }
    inline long     Box::getX2() const { return x2_; }
    inline long     Box::getY2() const { return y2_; }
    inline string   Box::getName() const { return name_; }
    inline long     Box::getHeight() const { return y2_ - y1_; }
    inline long     Box::getWidth() const { return x2_ - x1_; }

    // Question 4 : surcharge de <<
    ostream&        operator<<(std::ostream &os, const Box &box);
}
