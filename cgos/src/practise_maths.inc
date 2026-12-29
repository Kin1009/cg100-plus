/* V210PRACT: Practise's maths questions (practise.c includes it; docs/PRACTISE.md). For AQA's A-level Maths and Further Maths.
   A line is a way to ask one type: the type, its form's fields in their order with ; between (x_usual.c has the marks: [2..9] {@1*@2} <[1..4]>),
   the question, the answer, what stands before the box, the unit behind it. A type's lines go from easy to hard, one after the other.
     the question: $...$ is maths, %3 the text that went into field 3, @1 and {...} the numbers drawn
     the answer: one letter and :, then the answer from the numbers drawn, or #Name: the form's own answer with this name (its beginning; #
     alone: the first). A * after it: the rows under it that have no name too.
       n  numbers to 3 significant figures, in any order      e  exact values, in any order      o  exact values in this order
       z  a complex number      f  a function, in any form      p  multiplied out, up to its last power      k  factorised      s  split into fractions
       +  an integral: + c */
typedef struct { uint16_t id; char const *set, *ask, *ans, *label, *unit; } way_t;
#define DG "\x9c"
#define ALPHA_ "\xe6\x40"
#define BETA_ "\xe6\x41"
#define GAMMA_ "\xe6\x42"
#define SQ_ "\xe5\xc2"
static way_t const ways[] = {
    { XS_STAT, "x^(2)+[2..12:2]x+[1..9]", "Find the least value of $%0$.", "e:{@2-@1*@1/4}", "", "" },
    { XS_STAT, "<[-3..-1][4..6]>2x^(3)-{3*(@1+@2)}x^(2)+{6*@1*@2}x+[1..9]", "The curve $Y=%0$ has two stationary points. Find both values of x.", "e:@1,@2", "x =", "" },
    { XS_TANGENT, "x^(3)+[-5..5]x^(2)+[1..9];[1..4]", "Find the gradient of $Y=%0$ where $x=%1$.", "e:{3*@3*@3+2*@1*@3}", "", "" },
    { XS_TANGENT, "x^(2)+[2..6]x+[1..9];[1..4]", "Find the tangent to $Y=%0$ at the point where $x=%1$.", "f:{2*@3+@1}x+{@2-@3*@3}", "y =", "" },
    { XS_AREA, "x^(2)+[1..6];;;[0..2];[3..5]", "Find the exact area between $Y=%0$, the x-axis and the lines $x=%3$ and $x=%4$.", "e:#Area", "", "" },
    { XS_AREA, "[2..6]x-x^(2)", "The curve $Y=%0$ and the x-axis enclose a region. Find its exact area.", "e:#Area", "", "" },
    { XS_SUBST, "2x(x^(2)+[1..5])^([2..3]);x^(2)+@1;0;1", "Find the exact area under $Y=%0$ between $x=0$ and $x=1$.", "e:{((1+@1)^(@2+1)-@1^(@2+1))/(@2+1)}", "", "" },
    { XS_PARTS, "x*e^([2..6]x)", "Integrate $xe^(@1x)$ with respect to x.", "+:((xe^(@1x))/(@1))-((e^(@1x))/({@1*@1}))", "", "" },
    { XS_PARTS, "x*sin([2..6]x)", "Integrate $xsin(@1x)$ with respect to x.", "+:((sin(@1x))/({@1*@1}))-((xcos(@1x))/(@1))", "", "" },
    { XS_PARTS, "x^([2..4])*ln(x);;1;2", "Find the exact area under $Y=x^(@1)ln(x)$ between $x=1$ and $x=2$.", "e:#", "", "" },
    { XS_IMPLICIT, "<[1..5][1..5]>x^(2)+Y^(2)={@1*@1+@2*@2};@1;@2", "Find the gradient of the curve $%0$ at the point $(@1,@2)$.", "e:#Gradient", "", "" },
    { XS_IMPLICIT, "<[1..4][1..4]>x^(2)+xY+Y^(2)={@1*@1+@1*@2+@2*@2};@1;@2", "Find the gradient of the curve $%0$ at the point $(@1,@2)$.", "e:#Gradient", "", "" },
    { XS_PARAM, "T^(2)+[1..5];[2..6]T;[1..4]", "A curve has $x=%0$ and $Y=%1$. Find its gradient where $T=%2$.", "e:#Gradient", "", "" },
    { XS_PARAM, "T^(3);T^(2)+[1..5]T;[1..3]", "A curve has $x=%0$ and $Y=%1$. Find dy/dx in terms of t.", "f:((2T+@1)/(3T^(2)))", "dy/dx =", "" },
    { XS_TRIG, "[3..9]sin(x)=[1..2]", "Solve $%0$ for x from 0" DG " to 360" DG ". Give 3 significant figures.", "n:#x*", "x =", DG },
    { XS_TRIG, "tan(x)=[2..9]", "Solve $%0$ for x from 0" DG " to 360" DG ". Give 3 significant figures.", "n:#x*", "x =", DG },
    { XS_TRIG, "[2..9]cos(2x)=1", "Solve $%0$ for x from 0" DG " to 360" DG ". Give 3 significant figures.", "n:#x*", "x =", DG },
    { XS_RFORM, "[2..9]sin(x)+[2..9]cos(x);#0", "$%0$ is written as R sin(x+" ALPHA_ ") with R above 0. Find R exactly.", "e:sqrt({@1*@1+@2*@2})", "R =", "" },
    { XS_RFORM, "[2..9]sin(x)+[2..9]cos(x);#0", "$%0$ is written as R sin(x+" ALPHA_ ") with " ALPHA_ " acute. Find " ALPHA_ " in degrees, to 3 significant figures.", "n:{atan(@2/@1)}", ALPHA_ " =", DG },
    { XS_TRIANGLE, "[5..9];[5..9];;;;[30..120:5]", "In triangle ABC, a = %0 cm, b = %1 cm and C = %5" DG ". Find c to 3 significant figures.", "n:#c", "c =", "cm" },
    { XS_TRIANGLE, "[6..9];[6..9];[6..9]", "In triangle ABC, a = %0 cm, b = %1 cm and c = %2 cm. Find A to 3 significant figures.", "n:#A=", "A =", DG },
    { XS_TRIANGLE, ";;[5..12];[35..70:5];[40..80:5]", "In triangle ABC, c = %2 cm, A = %3" DG " and B = %4" DG ". Find a to 3 significant figures.", "n:#a", "a =", "cm" },
    { XS_SECTOR, "[3..12];[0.5..2.3:0.2]", "A sector has radius %0 cm and angle %1 radians. Find its area.", "n:#Sector", "", "cm" SQ_ },
    { XS_SECTOR, "[3..12];;[4..15]", "An arc of a circle with radius %0 cm is %2 cm long. Find its angle in radians, to 3 significant figures.", "n:{@2/@1}", "", "rad" },
    { XS_SECTOR, "[3..12];[0.5..2.3:0.2]", "A sector has radius %0 cm and angle %1 radians. Find the area between its arc and its chord, to 3 significant figures.", "n:#Segment", "", "cm" SQ_ },
    { XS_CIRCLE, "<[-5..5][-5..5][2..8]>x^(2)+Y^(2)-{2*@1}x-{2*@2}Y={@3*@3-@1*@1-@2*@2}", "Find the centre of the circle $%0$.", "o:@1,@2", "x, y =", "" },
    { XS_CIRCLE, "<[-5..5][-5..5][2..8]>x^(2)+Y^(2)-{2*@1}x-{2*@2}Y={@3*@3-@1*@1-@2*@2}", "Find the radius of the circle $%0$.", "e:@3", "", "" },
    { XS_DISC, "x^(2)+[2..12:2]x+K=0;#1", "$%0$ has equal roots. Find k.", "e:{@1*@1/4}", "k =", "" },
    { XS_DISC, "<[2..6]>x^(2)+K*x+{@1*@1}=0;#1", "$x^(2)+Kx+{@1*@1}=0$ has equal roots. Find both values of k.", "e:{2*@1},{-2*@1}", "k =", "" },
    { XS_FACTOR, "<[1..4][-5..-1][5..7]>x^(3)-{@1+@2+@3}x^(2)+{@1*@2+@2*@3+@1*@3}x-{@1*@2*@3};x-@1", "$x-@1$ is a factor of $%0$. Factorise it fully.", "k:(x-@1)(x-@2)(x-@3)", "", "" },
    { XS_PFRAC, "<[1..4][1..4][2..6][2..6]>(({@3+@4}x+{@3*@2-@4*@1})/((x-@1)(x+@2)))", "Write $%0$ in partial fractions.", "s:((@3)/(x-@1))+((@4)/(x+@2))", "", "" },
    { XS_BINOM, "(1+[2..5]x)^([4..8]);3", "Expand $%0$ in ascending powers of x, up to the term in $x^(2)$.", "p:1+{@1*@2}x+{@1*@1*@2*(@2-1)/2}x^(2)", "", "" },
    { XS_BINOM, "(1-[2..5]x)^(-[1..3]);3", "Expand $%0$ in ascending powers of x, up to the term in $x^(2)$.", "p:1+{@1*@2}x+{@1*@1*@2*(@2+1)/2}x^(2)", "", "" },
    { XS_COEF, "(1+[2..5]x)^([5..8]);;[2..3]", "Find the coefficient of $x^(%2)$ in the expansion of $%0$.", "e:#Coefficient", "", "" },
    { XS_COEF, "([2..3]-[2..5]x)^([5..7]);;[2..4]", "Find the coefficient of $x^(%2)$ in the expansion of $%0$.", "e:#Coefficient", "", "" },
    { XS_LOGS, "[2..5]^(x)=[10..90]", "Solve $%0$. Give 3 significant figures.", "n:#x", "x =", "" },
    { XS_LOGS, "e^([2..5]x)=[3..20]", "Solve $%0$. Give the exact answer.", "e:#x", "x =", "" },
    { XS_LOGS, "ln(x)+ln(x+[1..5])=ln([6..30])", "Solve $%0$. Give the exact answer.", "e:#x", "x =", "" },
    { XS_SEQ, "#1;;;;;;;[1..4]N^(2)+[1..9]N", "The sum of the first n terms of an arithmetic series is $%7$. Find its common difference.", "e:{2*@1}", "d =", "" },
    { XS_SEQ, "#1;;;;;;;[1..4]N^(2)+[1..9]N", "The sum of the first n terms of an arithmetic series is $%7$. Find its nth term.", "f:{2*@1}N+{@2-@1}", "", "" },
    { XS_ROOT, "x^(3)-[2..4]x-[5..9];;;;;;[2..3];1", "Newton-Raphson for $%0=0$ starts at $x=%6$. Find the next value, to 3 significant figures.", "n:{@3-(@3^3-@1*@3-@2)/(3*@3^2-@1)}", "x =", "" },
    { XS_ROOT, ";;;#1;([2..4]x+[5..9])^(((1)/(3)));;[2..3];2", "An iteration starts at $x=%6$. From each x the next one is $%4$. Do it twice, to 3 significant figures.", "n:{(@1*(@1*@3+@2)^(1/3)+@2)^(1/3)}", "x =", "" },
    { XS_NORMAL, "<[40..60:5][4..8][-6..9]>@1;@2;;{@1+@3}", "X is Normal with mean @1 and standard deviation @2. Find the probability that X is below {@1+@3}, to 3 significant figures.", "n:#", "", "" },
    { XS_NORMAL, "[40..60:5];[4..8];;;;[0.05..0.4:0.05]", "X is Normal with mean %0 and standard deviation %1. X is below x with probability %5. Find x to 3 significant figures.", "n:#x", "x =", "" },
    { XS_BDIST, "[10..20];[0.2..0.5:0.05];[2..7]", "X is binomial with n = %0 and p = %1. Find P(X = %2) to 3 significant figures.", "n:#P(", "", "" },
    { XS_BDIST, "[10..20];[0.2..0.5:0.05];;[2..7]", "X is binomial with n = %0 and p = %1. Find P(X\x10%3) to 3 significant figures.", "n:#P(", "", "" },
    { XS_COND, "[0.4..0.6:0.05];[0.3..0.5:0.05];[0.1..0.25:0.05]", "P(A) = %0, P(B) = %1 and P(A and B) = %2. Find P(A or B).", "n:{@1+@2-@3}", "", "" },
    { XS_COND, "[0.4..0.6:0.05];[0.3..0.5:0.05];[0.1..0.25:0.05]", "P(A) = %0, P(B) = %1 and P(A and B) = %2. Find P(A given B) to 3 significant figures.", "n:{@3/@2}", "", "" },
    { XS_SUVAT, ";[2..12];;[1..3];[3..8]", "A car moving at %1 m/s speeds up at %3 m/s" SQ_ " for %4 s. Find its speed then.", "n:#v", "v =", "m/s" },
    { XS_SUVAT, ";[2..12];;[1..3];[3..9]", "A car moving at %1 m/s speeds up at %3 m/s" SQ_ " for %4 s. Find how far it goes in that time.", "n:#s", "s =", "m" },
    { XS_SUVAT, "<[2..12][1..3:0.5][4..10:2]>{@1*@3+@2*@3*@3/2};@1;;;@3", "A car moving at %1 m/s speeds up steadily and goes %0 m in %4 s. Find its acceleration.", "n:#a", "a =", "m/s" SQ_ },
    { XS_VARACC, ";T^(3)-[3..9]T^(2)+[2..20]T;;;;;;;[1..5]", "A particle on a line is $%1$ metres from O after t seconds. Find its velocity when $T=%8$.", "e:{3*@3*@3-2*@1*@3+@2}", "v =", "m/s" },
    { XS_VARACC, ";T^(3)-[3..9]T^(2)+[2..20]T;;;;;;;[1..5]", "A particle on a line is $%1$ metres from O after t seconds. Find its acceleration when $T=%8$.", "e:{6*@3-2*@1}", "a =", "m/s" SQ_ },
    { XS_VARACC, "#1;[3..9:3]T^(2)-[2..8:2]T;;;;;0;;[2..5]", "A particle starts at O. Its velocity after t seconds is $%1$ m/s. Find its displacement from O when $T=%8$.", "e:{@1*@3^3/3-@2*@3^2/2}", "s =", "m" },
    { XS_PROJ, "[15..40];[20..60:5]", "A ball is kicked from level ground at %0 m/s, %1" DG " above the horizontal. Find its greatest height, with g = 9.8 m/s" SQ_ ", to 3 significant figures.", "n:#H", "", "m" },
    { XS_PROJ, "[15..40];[20..60:5]", "A ball is kicked from level ground at %0 m/s, %1" DG " above the horizontal. Find how far away it lands, with g = 9.8 m/s" SQ_ ", to 3 significant figures.", "n:#R", "", "m" },
    { XS_FMA, ";[-8..8];[1..8];[1..8];[-8..8];;;[2..5]", "Forces of (%1, %2) N and (%3, %4) N act on a mass of %7 kg. Find the size of its acceleration, to 3 significant figures.", "n:{sqrt((@1+@3)^2+(@2+@4)^2)/@5}", "a =", "m/s" SQ_ },
    /* Further Maths */
    { XS_FZ, "[1..5]+[1..5]i;[1..4]-[1..3]i", "$Z=%0$ and $W=%1$. Find $ZW$.", "z:{@1*@3+@2*@4}+{@2*@3-@1*@4}i", "", "" },
    { XS_FZ, "[1..6]-[1..6]i", "$Z=%0$. Find the modulus of z exactly.", "e:sqrt({@1*@1+@2*@2})", "|z| =", "" },
    { XS_FZ, "[1..5]+[1..5]i;[1..4]-[1..3]i", "$Z=%0$ and $W=%1$. Find $((Z)/(W))$ in the form a+bi.", "z:#z/w", "", "" },
    { XS_FMAT, "[1..6],[-4..4];[-4..4],[1..6]", "The rows of a matrix are (%0) and (%1). Find its determinant.", "e:{@1*@4-@2*@3}", "", "" },
    { XS_FEIG, "<[2..6][-3..1][-2..5]>@3,{@1-@3};{@3-@2},{@1+@2-@3}", "The rows of a matrix are (%0) and (%1). Find both eigenvalues.", "e:@1,@2", "\xe6\x4a =", "" },
    { XS_FROOTS, "x^(3)+[-5..5]x^(2)+[1..6]x+[1..9]=0;;;A^(2)+B^(2)+C^(2)", "The roots of $%0$ are " ALPHA_ ", " BETA_ " and " GAMMA_ ". Find " ALPHA_ SQ_ "+" BETA_ SQ_ "+" GAMMA_ SQ_ ".", "e:{@1*@1-2*@2}", "", "" },
    { XS_FSUM, "R^(2)+[1..5];1;[10..30:5]", "Find the sum of $%0$ for r from 1 to %2.", "e:{@2*(@2+1)*(2*@2+1)/6+@1*@2}", "", "" },
    { XS_FMAC, "e^([2..6]x);2", "Find the Maclaurin series of $%0$ up to the term in $x^(2)$.", "p:1+@1x+{@1*@1/2}x^(2)", "", "" },
    { XS_FMAC, "ln(1+[2..10:2]x);2", "Find the Maclaurin series of $%0$ up to the term in $x^(2)$.", "p:@1x-{@1*@1/2}x^(2)", "", "" },
    { XS_FPOLAR, "[3..6]+[1..3:2]cos(theta)", "Find the exact area inside the polar curve $r=%0$.", "e:(({2*@1*@1+@2*@2})/(2))pi", "", "" },
    { XS_FCROSS, "[1..4],[-3..3],[1..4];[-3..3],[1..4],[-3..3]", "Find the vector product of (%0) and (%1).", "o:{@2*@6-@3*@5},{@3*@4-@1*@6},{@1*@5-@2*@4}", "", "" },
    { XS_MCOL, "[1..4];[1..4];[5..9];[1..3];;;[0.2..0.8:0.1]", "A (%0 kg, %2 m/s) hits B (%1 kg, %3 m/s, the same way) on a line. e = %6. Find the velocity of B after it, to 3 significant figures.", "n:{(@1*@3+@2*@4+@1*@5*(@3-@4))/(@1+@2)}", "", "m/s" },
    { XS_FPOIS, "[2..6:0.5];;;;;;[1..6]", "X is Poisson with mean %0. Find P(X = %6) to 3 significant figures.", "n:{e^(~@1)*@1^@2/@2!}", "", "" },
};
