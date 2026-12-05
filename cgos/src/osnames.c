/* Frankenstein (fx-CG50): the CG100 OS's strings that the Catalog and the
   Distribution app read straight from the CG100's flash (os_str() in
   catalog.c and dist.c). On the CG50 those addresses hold something else, so
   the strings are typed here, in Casio's own character codes, by the address
   they have in OS 02.20.

   They are not only shown: an item's label is typed into the line, read back
   as token text (cat_token_text), matched by the help (cat_help_by_name) and
   by fn_stat.c / fn_dist.c (stat_token_ascii, dist_token_ascii), so each must
   be the OS's exact bytes. Catalog labels and row names are upstream's own
   lists in tools/mkcatalog.py (which made catalog_data.h by finding each one
   in the OS) in the same order as catalog_data.h's offsets; checked against
   the real OS's frames in cgos/tests/catalog_frames and distref. Strings no
   frame shows are marked "unconfirmed". A comment gives the text of a label
   with codes outside ASCII. */
#include "osnames.h"

#ifndef M2_HOST                 /* the simulator reads its OS image instead */
typedef struct { uint32_t addr; char const *s; } osname_t;

/* sorted by address (os_name50 searches it) */
static osname_t const names[670] = {
    { 0x801a1eb8, "Pre-set Windows" },
    { 0x801a1f04, "\220 Minimum" },  /* x Minimum */
    { 0x801a1f0e, "\220 Maximum" },  /* x Maximum */
    { 0x801a1f18, "\220 Scale" },  /* x Scale */
    { 0x801a1f20, "\220 Dot Value" },  /* x Dot Value */
    { 0x801a1f2c, "\346\361 Minimum" },  /* y Minimum */
    { 0x801a1f37, "\346\361 Maximum" },  /* y Maximum */
    { 0x801a1f42, "\346\361 Scale" },  /* y Scale */
    { 0x801a1f4b, "T,\346G Minimum" },  /* T,θ Minimum */
    { 0x801a1f58, "T,\346G Maximum" },  /* T,θ Maximum */
    { 0x801a1f65, "T,\346G Pitch" },  /* T,θ Pitch */
    { 0x801a204a, "Catalog" },
    { 0x801a2062, "All" },
    { 0x801a2066, "History (Pin \346\352)" },  /* History (Pin <pin>) */
    { 0x801a2077, "No Data" },  /* unconfirmed */
    { 0x801a207f, "Function Analysis" },
    { 0x801a20a3, "Probability" },
    { 0x801a20af, "Numeric Calc" },
    { 0x801a20c9, "Vector" },
    { 0x801a20d7, "Matrix" },
    { 0x801a20e5, "Complex Number" },
    { 0x801a2103, "Statistics" },
    { 0x801a210e, "Distribution" },
    { 0x801a211b, "Angle/Coord/Sexa" },
    { 0x801a212c, "Hyperbolic Calc" },
    { 0x801a213c, "Engineer Symbol" },
    { 0x801a214c, "Unit Conversions" },
    { 0x801a215d, "Variable Data" },
    { 0x801a2176, "X" },
    { 0x801a2178, "Y" },
    { 0x801a217a, "Graph" },
    { 0x801a2180, "Point Coordinates" },
    { 0x801a2192, "Input" },
    { 0x801a2198, "Result" },
    { 0x801a219f, "Test" },
    { 0x801a21a4, "Confidence Interval" },
    { 0x801a21c5, "Table" },
    { 0x801a21cb, "Recursion" },
    { 0x801a21d5, "Equation" },
    { 0x801a21de, "Spreadsheet" },
    { 0x801a21ea, "1st Derivative (d/d\220)" },  /* 1st Derivative (d/dx) */
    { 0x801a2200, "2nd Derivative (d\345\302/d\220\345\302)" },  /* 2nd Derivative (d²/dx²) */
    { 0x801a221a, "Integration (\346\273)" },  /* Integration (∫) */
    { 0x801a222b, "Summation (\345Q)" },  /* Summation (Σ) */
    { 0x801a223a, "Solve Equation (SolveN)" },
    { 0x801a2269, "Remainder of Integer\271Integer" },  /* Remainder of Integer÷Integer */
    { 0x801a2286, "Integer Part of Int\271Int" },  /* Integer Part of Int÷Int */
    { 0x801a229e, "Simplification" },
    { 0x801a22ad, "Function Minimum" },
    { 0x801a22be, "Function Maximum" },
    { 0x801a22cf, "Factorial (!)" },
    { 0x801a22dd, "Permutation (\345\261)" },  /* Permutation (P) */
    { 0x801a22ee, "Combination (\034)" },  /* Combination (C) */
    { 0x801a22fe, "Random Number (0 to 1)" },
    { 0x801a2315, "Random Integer (n to m)" },
    { 0x801a232d, "Random Number (Normal)" },
    { 0x801a2344, "Random Number (Binomial)" },
    { 0x801a235d, "Random Num (0 to 1) to List" },
    { 0x801a2379, "Random Sample from List" },
    { 0x801a2391, "GCD" },
    { 0x801a2395, "LCM" },
    { 0x801a2399, "Absolute Value" },
    { 0x801a23a8, "Integer Part" },
    { 0x801a23b5, "Fraction Part" },
    { 0x801a23c3, "Round Off" },
    { 0x801a23cd, "Largest Integer" },
    { 0x801a23dd, "Round Internal" },
    { 0x801a23ec, "Division Remainder" },
    { 0x801a23ff, "Remainder Exponentiation" },
    { 0x801a2418, "Dot Product" },
    { 0x801a2424, "Cross Product" },
    { 0x801a2432, "2-Vector Angle" },
    { 0x801a2441, "Unit Vector" },
    { 0x801a244d, "Vector Norm" },
    { 0x801a2459, "Inverse Matrix" },
    { 0x801a2468, "Determinant" },
    { 0x801a2474, "Matrix Transpose" },
    { 0x801a2485, "Matrix Identity" },
    { 0x801a2495, "Row Echelon Form" },
    { 0x801a24a6, "Reduced Row Echelon Form" },
    { 0x801a24bf, "Matrix Augment" },
    { 0x801a24ce, "Fill Matrix" },
    { 0x801a24da, "Dimensions" },
    { 0x801a24e5, "Norm of a Complex Number" },
    { 0x801a24fe, "Argument" },
    { 0x801a2507, "Complex Conjugate" },
    { 0x801a2519, "Real Part" },
    { 0x801a2523, "Imaginary Part" },
    { 0x801a2532, "List" },
    { 0x801a2537, "Fill List" },
    { 0x801a2541, "Generate Sequence" },
    { 0x801a2553, "Minimum" },
    { 0x801a255b, "Maximum" },
    { 0x801a2563, "Mean" },
    { 0x801a2568, "Median" },
    { 0x801a256f, "Combine Lists" },
    { 0x801a257d, "Sum of List Elements" },
    { 0x801a2592, "List Product" },
    { 0x801a259f, "Cumulative Frequency" },
    { 0x801a25b4, "Data Percentages" },
    { 0x801a25c5, "List Data Diff" },
    { 0x801a25d4, "Estimated x-Data" },
    { 0x801a25e5, "Estimated y-Data" },
    { 0x801a25f6, "Sample Standard Deviation" },
    { 0x801a2610, "Population Standard Deviation" },
    { 0x801a262e, "Unbiased Variance" },
    { 0x801a2640, "Population Variance" },
    { 0x801a2654, "List to Matrix" },
    { 0x801a2663, "Matrix to List" },
    { 0x801a26ea, "Normal Cumulative Dist" },
    { 0x801a2701, "Inverse Normal Cumul Dist" },
    { 0x801a271b, "t Probability Density" },
    { 0x801a2731, "t Cumulative Distribution" },
    { 0x801a274b, "Inverse t Cumulative Dist" },
    { 0x801a2765, "\346V\345\302 Probability Density" },  /* χ² Probability Density */
    { 0x801a277e, "\346V\345\302 Cumulative Distribution" },  /* χ² Cumulative Distribution */
    { 0x801a279b, "Inverse \346V\345\302 Cumulative Dist" },  /* Inverse χ² Cumulative Dist */
    { 0x801a27b8, "F Probability Density" },
    { 0x801a27ce, "F Cumulative Distribution" },
    { 0x801a27e8, "Inverse F Cumulative Dist" },
    { 0x801a2802, "Binomial Probability" },
    { 0x801a2817, "Binomial Cumulative Dist" },
    { 0x801a2830, "Inverse Binomial Cumulative Dist" },
    { 0x801a2851, "Poisson Probability" },
    { 0x801a2865, "Poisson Cumulative Dist" },
    { 0x801a287d, "Inverse Poisson Cumul Dist" },
    { 0x801a2898, "Geometric Probability" },
    { 0x801a28ae, "Geometric Cumulative Dist" },
    { 0x801a28c8, "Inverse Geometric Cumul Dist" },
    { 0x801a28e5, "Hypergeometric Probability" },
    { 0x801a2900, "Hypergeometric Cumul Dist" },
    { 0x801a291a, "Inverse Hypergeo Cumul Dist" },
    { 0x801a2936, "Degrees" },
    { 0x801a293e, "Radians" },
    { 0x801a2946, "Gradians" },
    { 0x801a294f, "Rectangular to Polar" },
    { 0x801a2964, "Polar to Rectangular" },
    { 0x801a2979, "Degs Mins Secs" },
    { 0x801a2988, "Decimal to Sexagesimal" },
    { 0x801a299f, "sinh" },
    { 0x801a29a4, "cosh" },
    { 0x801a29a9, "tanh" },
    { 0x801a29ae, "sinh\345\312" },  /* sinh⁻¹ */
    { 0x801a29b5, "cosh\345\312" },  /* cosh⁻¹ */
    { 0x801a29bc, "tanh\345\312" },  /* tanh⁻¹ */
    { 0x801a29c3, "Milli" },
    { 0x801a29c9, "Micro" },
    { 0x801a29cf, "Nano" },
    { 0x801a29d4, "Pico" },
    { 0x801a29d9, "Femto" },
    { 0x801a29df, "Kilo" },
    { 0x801a29e4, "Mega" },
    { 0x801a29e9, "Giga" },
    { 0x801a29ee, "Tera" },
    { 0x801a29f3, "Peta" },
    { 0x801a29f8, "Exa" },
    { 0x801a29fc, "Length" },
    { 0x801a2a03, "Area" },
    { 0x801a2a08, "Volume" },
    { 0x801a2a0f, "Time" },
    { 0x801a2a14, "Temperature" },
    { 0x801a2a20, "Velocity" },
    { 0x801a2a29, "Mass" },
    { 0x801a2a2e, "Force" },
    { 0x801a2a34, "Pressure" },
    { 0x801a2a3d, "Energy" },
    { 0x801a2a44, "Power" },
    { 0x801a2a4a, "Data Items" },
    { 0x801a2a55, "Data x Mean" },
    { 0x801a2a61, "Data x Sum" },
    { 0x801a2a6c, "x-Data Sum of Squares" },
    { 0x801a2a82, "x-Data Population Std Dev" },
    { 0x801a2a9c, "x-Data Sample Std Dev" },
    { 0x801a2ab2, "X-Data Minimum" },
    { 0x801a2ac1, "X-Data Maximum" },
    { 0x801a2ad0, "Data y Mean" },
    { 0x801a2adc, "Data y Sum" },
    { 0x801a2ae7, "y-Data Sum of Squares" },
    { 0x801a2afd, "xy-Data Products Sum" },
    { 0x801a2b12, "y-Data Population Std Dev" },
    { 0x801a2b2c, "y-Data Sample Std Dev" },
    { 0x801a2b42, "Y-Data Minimum" },
    { 0x801a2b51, "Y-Data Maximum" },
    { 0x801a2b60, "a Regression Coefficient" },
    { 0x801a2b79, "b Regression Coefficient" },
    { 0x801a2b92, "c Regression Coefficient" },
    { 0x801a2bab, "d Regression Coefficient" },
    { 0x801a2bc4, "e Regression Coefficient" },
    { 0x801a2bdd, "Correlation Coefficient" },
    { 0x801a2bf5, "Coefficient of Determination" },
    { 0x801a2c12, "Error Mean Square" },
    { 0x801a2c24, "1st Quartile" },
    { 0x801a2c31, "Input Data Median" },
    { 0x801a2c43, "3rd Quartile" },
    { 0x801a2c50, "Input Data Mode" },
    { 0x801a2c60, "Summary Point Coords x\345\321" },  /* Summary Point Coords x₁ */
    { 0x801a2c79, "Summary Point Coords x\345\322" },  /* Summary Point Coords x₂ */
    { 0x801a2c92, "Summary Point Coords x\345\323" },  /* Summary Point Coords x₃ */
    { 0x801a2cab, "Summary Point Coords y\345\321" },  /* Summary Point Coords y₁ */
    { 0x801a2cc4, "Summary Point Coords y\345\322" },  /* Summary Point Coords y₂ */
    { 0x801a2cdd, "Summary Point Coords y\345\323" },  /* Summary Point Coords y₃ */
    { 0x801a2cf6, "Sample Size" },
    { 0x801a2d02, "Sample Mean" },
    { 0x801a2d28, "Sample 1 Size" },
    { 0x801a2d36, "Sample 2 Size" },
    { 0x801a2d44, "Sample 1 Mean" },
    { 0x801a2d52, "Sample 2 Mean" },
    { 0x801a2d60, "Sample 1 Standard Deviation" },
    { 0x801a2d7c, "Sample 2 Standard Deviation" },
    { 0x801a2d98, "Sample p Standard Deviation" },
    { 0x801a2db4, "Estimated Sample Proportion" },
    { 0x801a2dd0, "Estim Sample 1 Proportion" },
    { 0x801a2dea, "Estim Sample 2 Proportion" },
    { 0x801a2e04, "Degree of Freedom" },
    { 0x801a2e16, "Standard Error" },
    { 0x801a2e25, "p Value of Factor A" },
    { 0x801a2e39, "F Value of Factor A" },
    { 0x801a2e4d, "Factor A Degrees of Freedom" },
    { 0x801a2e69, "Factor A Sum of Squares" },
    { 0x801a2e81, "Factor A Mean Squares" },
    { 0x801a2e97, "p Value of Factor B" },
    { 0x801a2eab, "F Value of Factor B" },
    { 0x801a2ebf, "Factor B Degrees of Freedom" },
    { 0x801a2edb, "Factor B Sum of Squares" },
    { 0x801a2ef3, "Factor B Mean Squares" },
    { 0x801a2f09, "Factor AB p Value" },
    { 0x801a2f1b, "Factor AB F Value" },
    { 0x801a2f2d, "Factor AB Deg of Freedom" },
    { 0x801a2f46, "Factor AB Sum of Squares" },
    { 0x801a2f5f, "Factor AB Mean Squares" },
    { 0x801a2f76, "Error Degrees of Freedom" },
    { 0x801a2f8f, "Error Sum of Squares" },
    { 0x801a2fa4, "Confidence Int Lower Limit" },
    { 0x801a2fbf, "Confidence Int Upper Limit" },
    { 0x801a2fda, "x Inverse" },
    { 0x801a2fe4, "x1 Inverse" },
    { 0x801a2fef, "x2 Inverse" },
    { 0x801a2ffa, "Normal Cumulative Dist Lower" },
    { 0x801a3017, "Normal Cumulative Dist Upper" },
    { 0x801a3034, "t Cumulative Dist Lower" },
    { 0x801a304c, "t Cumulative Dist Upper" },
    { 0x801a3064, "Function Table Result" },
    { 0x801a307a, "Recursion Table Result" },
    { 0x801a3091, "Hi-Ord Coeff" },
    { 0x801a309e, "Hi-Ord Solutions" },
    { 0x801a30af, "Linear Coeffs" },
    { 0x801a30bd, "Linear Solutions" },
    { 0x801a30ce, "Symbol" },
    { 0x801a30e9, "a (Regression)" },
    { 0x801a30f8, "And" },
    { 0x801a30fc, "b (Regression)" },
    { 0x801a310b, "c (Regression)" },
    { 0x801a311a, "d (Regression)" },
    { 0x801a3129, "e (Regression)" },
    { 0x801a3138, "Int\271" },  /* Int÷ */
    { 0x801a313d, "n (Recursion)" },
    { 0x801a314b, "n (Statistics)" },
    { 0x801a3168, "Norm() (Matrix/Vector)" },
    { 0x801a317f, "\345\262 (Graph)" },  /* r (Graph) */
    { 0x801a318a, "r (Regression)" },
    { 0x801a3199, "Rmdr" },
    { 0x801a319e, "\345\263 (Graph)" },  /* x (Graph) */
    { 0x801a31a9, "\346\361 (Graph)" },  /* y (Graph) */
    { 0x801a31b4, "\234 (Degrees)" },  /* ° (Degrees) */
    { 0x801a31c0, "\254 (Radians)" },  /* ʳ (Radians) */
    { 0x801a31cc, "\274 (Gradians)" },  /* ᵍ (Gradians) */
    { 0x801a31db, "\013 (Engineer Symbol)" },  /* E (Engineer Symbol) */
    { 0x801a31ef, "\012 (Engineer Symbol)" },  /* P (Engineer Symbol) */
    { 0x801a3203, "\011 (Engineer Symbol)" },  /* T (Engineer Symbol) */
    { 0x801a3217, "\010 (Engineer Symbol)" },  /* G (Engineer Symbol) */
    { 0x801a322b, "\007 (Engineer Symbol)" },  /* M (Engineer Symbol) */
    { 0x801a323f, "\006 (Engineer Symbol)" },  /* k (Engineer Symbol) */
    { 0x801a3253, "\005 (Engineer Symbol)" },  /* m (Engineer Symbol) */
    { 0x801a3267, "\004 (Engineer Symbol)" },  /* µ (Engineer Symbol) */
    { 0x801a327b, "\003 (Engineer Symbol)" },  /* n (Engineer Symbol) */
    { 0x801a328f, "\002 (Engineer Symbol)" },  /* p (Engineer Symbol) */
    { 0x801a32a3, "\001 (Engineer Symbol)" },  /* f (Engineer Symbol) */
    { 0x801a32f0, "\346\373\265 (Sci Notation)" },  /* ×⏨ (Sci Notation) */
    { 0x801a3303, "\346\364\346\365\346\350 (Sci Notation)" },  /* ×10□ (Sci Notation) */
    { 0x801a331d, "Or" },
    { 0x801a3324, "Xor" },
    { 0x801a340d, "n" },
    { 0x801a34bf, "Vct " },
    { 0x801a34c4, "Mat " },
    { 0x801a34c9, "Ans" },
    { 0x801a41d0, "Lower" },
    { 0x801a41d6, "Upper" },
    { 0x801a41dc, "df" },
    { 0x801a41f8, "n1" },
    { 0x801a41fb, "n2" },
    { 0x801a4209, "\302" },  /* x̄ */
    { 0x801a420b, "\3021" },  /* x̄1 */
    { 0x801a420e, "\3022" },  /* x̄2 */
    { 0x801a426b, "sx" },
    { 0x801a426e, "sx1" },
    { 0x801a4272, "sx2" },
    { 0x801a42a6, "p" },
    { 0x801a42e4, "\021" },  /* ≠ */
    { 0x801a42e6, ">" },
    { 0x801a42e8, "<" },
    { 0x801a43b2, "\345Qx" },  /* Σx */
    { 0x801a43b6, "\345Qx\345\302" },  /* Σx² */
    { 0x801a43bc, "\346Qx" },  /* σx */
    { 0x801a43c5, "minX" },
    { 0x801a43cd, "Med" },
    { 0x801a43d4, "maxX" },
    { 0x801a43d9, "Mod" },
    { 0x801a4409, "\303" },  /* ȳ */
    { 0x801a440b, "\345Qy" },  /* Σy */
    { 0x801a440f, "\345Qy\345\302" },  /* Σy² */
    { 0x801a4415, "\346Qy" },  /* σy */
    { 0x801a4419, "sy" },
    { 0x801a441c, "\345Qxy" },  /* Σxy */
    { 0x801a442b, "minY" },
    { 0x801a4430, "maxY" },
    { 0x801a4441, "b" },
    { 0x801a4445, "d" },
    { 0x801a444b, "r\345\302" },  /* r² */
    { 0x801a444f, "MSe" },
    { 0x801a4522, "F" },
    { 0x801a452b, "z" },
    { 0x801a452d, "\177\307" },  /* p̂ */
    { 0x801a4530, "\177\3071" },  /* p̂1 */
    { 0x801a4534, "\177\3072" },  /* p̂2 */
    { 0x801a453a, "\346V\345\302" },  /* χ² */
    { 0x801a4542, "t" },
    { 0x801a4548, "se" },
    { 0x801a4551, "sp" },
    { 0x801a47cf, "xInv" },
    { 0x801a48cf, "x: Data value" },  /* unconfirmed */
    { 0x801a48de, "\346Q: Population standard" },  /* σ: Population standard */
    { 0x801a48f6, "deviation (\346Q>0)" },  /* deviation (σ>0) */
    { 0x801a4908, "\346K: Population mean" },  /* μ: Population mean */
    { 0x801a491d, "Lower: Lower boundary" },  /* unconfirmed */
    { 0x801a4934, "Upper: Upper boundary" },  /* unconfirmed */
    { 0x801a494b, "df: Degrees of freedom (df>0)" },  /* unconfirmed */
    { 0x801a496a, "df: Degrees of freedom" },  /* unconfirmed */
    { 0x801a4981, "(positive integer)" },  /* unconfirmed */
    { 0x801a4995, "n:df: Numerator degrees of" },  /* unconfirmed */
    { 0x801a49b1, "freedom (positive integer)" },  /* unconfirmed */
    { 0x801a49d0, "d:df: Denominator degrees" },  /* unconfirmed */
    { 0x801a49ec, "of freedom (positive integer)" },  /* unconfirmed */
    { 0x801a4a0d, "Numtrial: Number of trials" },  /* unconfirmed */
    { 0x801a4a2f, "p: Probability of success" },  /* unconfirmed */
    { 0x801a4a49, "(0\020p\0201)" },  /* (0≤p≤1), unconfirmed */
    { 0x801a4a51, "(0<p\0201)" },  /* (0<p≤1), unconfirmed */
    { 0x801a4a59, "\346J: Mean (\346J>0)" },  /* λ: Mean (λ>0), unconfirmed */
    { 0x801a4a69, "n: Number of trials from" },  /* unconfirmed */
    { 0x801a4a82, "population (0\020n\020N integer)" },  /* population (0≤n≤N integer), unconfirmed */
    { 0x801a4a9d, "M: Number of successes" },  /* unconfirmed */
    { 0x801a4ab4, "in population (0\020M\020N integer)" },  /* in population (0≤M≤N integer), unconfirmed */
    { 0x801a4ad2, "N: Population size" },  /* unconfirmed */
    { 0x801a4ae5, "(positive integer)" },  /* unconfirmed */
    { 0x801a4af8, "DisplayZ: Displays Z-Scores" },
    { 0x801a4b15, "List: List Number" },
    { 0x801a4b28, "L.List: List of Lower Values" },  /* unconfirmed */
    { 0x801a4b45, "U.List: List of Upper Values" },  /* unconfirmed */
    { 0x801a4ca0, ")" },
    { 0x801a4ca2, "=" },
    { 0x801a54e3, "u\345\336" },  /* uₙ */
    { 0x801a54e7, "u\345\336\345\333\345\316" },  /* uₙ₊₁ */
    { 0x801a5576, "v\345\336" },  /* vₙ */
    { 0x801a557a, "v\345\336\345\333\345\316" },  /* vₙ₊₁ */
    { 0x801a558a, "w\345\336" },  /* wₙ */
    { 0x801a558e, "w\345\336\345\333\345\316" },  /* wₙ₊₁ */
    { 0x801a5a2e, "Logic Operation" },
    { 0x801a5a3e, "Base Prefix" },
    { 0x801a5a4a, "Hex Value" },
    { 0x801a5a54, "Neg()" },
    { 0x801a5a5a, "Not()" },
    { 0x801a5a60, "and" },
    { 0x801a5a64, "or" },
    { 0x801a5a67, "xor" },
    { 0x801a5a6b, "xnor" },
    { 0x801a5a72, "h" },
    { 0x801a5a76, "o" },
    { 0x801a5a78, "\032" },  /* A */
    { 0x801a5a7a, "\033" },  /* B */
    { 0x801a5a7c, "\034" },  /* C */
    { 0x801a5a7e, "\035" },  /* D */
    { 0x801a5a80, "\036" },  /* E */
    { 0x801a5a82, "\037" },  /* F */
    { 0x801af6d9, "^" },
    { 0x801af6df, "~" },
    { 0x80405c64, "Abs()" },
    { 0x80405d24, "Angle(,)" },
    { 0x80405d50, "Arg()" },
    { 0x80405d6c, "Augment(,)" },
    { 0x80405db8, "BinomialCD(,)" },
    { 0x80405dd4, "BinomialPD(,)" },
    { 0x80405ef4, "CellIf(,,)" },
    { 0x80405f14, "CellMax()" },
    { 0x80405f38, "CellMean()" },
    { 0x80405f5c, "CellMedian()" },
    { 0x80405f80, "CellMin()" },
    { 0x80405fa4, "CellProd()" },
    { 0x80405fc4, "CellSum()" },
    { 0x80405fe4, "ChiCD(,,)" },
    { 0x8040600c, "ChiPD(,)" },
    { 0x80406188, "Conjg()" },
    { 0x804061b0, "cos()" },
    { 0x804061c0, "cos\345\312()" },  /* cos⁻¹() */
    { 0x804061d8, "cosh()" },
    { 0x804061e8, "cosh\345\312()" },  /* cosh⁻¹() */
    { 0x80406224, "CrossP(,)" },
    { 0x80406254, "Cuml()" },
    { 0x8040626c, "d/d\220(,)" },  /* d/dx(,) */
    { 0x80406280, "d\345\302/d\220\345\302(,)" },  /* d²/dx²(,) */
    { 0x804062f0, "Det()" },
    { 0x80406308, "Dim()" },
    { 0x80406344, "DotP(,)" },
    { 0x804063b8, "e^()" },
    { 0x80406414, "FCD(,,,)" },
    { 0x80406438, "Fill(,)" },
    { 0x80406454, "FMax(,,)" },
    { 0x80406470, "FMin(,,)" },
    { 0x80406490, "FPD(,,)" },
    { 0x804064a8, "Frac()" },
    { 0x804064d0, "GCD(,)" },
    { 0x804064e8, "GeoCD(,)" },
    { 0x80406504, "GeoPD(,)" },
    { 0x8040657c, "HypergeoCD(,,,)" },
    { 0x80406598, "HypergeoPD(,,,)" },
    { 0x804065c0, "Identity()" },
    { 0x804065e4, "ImP()" },
    { 0x80406604, "Int()" },
    { 0x8040661c, "\346\273(,,)" },  /* ∫(,,) */
    { 0x80406634, "Intg()" },
    { 0x80406658, "InvBinomialCD(,,)" },
    { 0x80406684, "InvChiCD(,)" },
    { 0x804066a8, "InvFCD(,,)" },
    { 0x804066cc, "InvGeoCD(,)" },
    { 0x804066f4, "InvHypergeoCD(,,,)" },
    { 0x80406720, "InvNormCD()" },
    { 0x80406748, "InvPoissonCD(,)" },
    { 0x80406768, "InvTCD(,)" },
    { 0x8040679c, "LCM(,)" },
    { 0x804067e8, "List\346\221Mat()" },  /* List→Mat() */
    { 0x804067fc, "ln()" },
    { 0x8040682c, "log()" },
    { 0x80406844, "logab(,)" },
    { 0x804068a8, "Mat\346\221List(,)" },  /* Mat→List(,) */
    { 0x804068c4, "Max()" },
    { 0x804068ec, "Mean()" },
    { 0x80406910, "Median()" },
    { 0x80406930, "Min()" },
    { 0x80406954, "MOD(,)" },
    { 0x80406968, "MOD_Exp(,,)" },
    { 0x804069d0, "NormCD(,)" },
    { 0x804069ec, "NormPD()" },
    { 0x80406a4c, "P()" },
    { 0x80406a7c, "Percent()" },
    { 0x80406b00, "PoissonCD(,)" },
    { 0x80406b28, "PoissonPD(,)" },
    { 0x80406b44, "Pol(,)" },
    { 0x80406b70, "Prod()" },
    { 0x80406ba8, "Q()" },
    { 0x80406bd4, "R()" },
    { 0x80406bf4, "RanBin#(,)" },
    { 0x80406c14, "RanInt#(,)" },
    { 0x80406c34, "RanList#()" },
    { 0x80406c54, "RanNorm#(,)" },
    { 0x80406c74, "RanSamp#(,)" },
    { 0x80406cb4, "Rec(,)" },
    { 0x80406cd4, "Ref()" },
    { 0x80406ce8, "ReP()" },
    { 0x80406d78, "RndFix()" },
    { 0x80406d98, "Rref()" },
    { 0x80406de0, "Seq(,,,,)" },
    { 0x80406e00, "\345Q(,,,)" },  /* Σ(,,,) */
    { 0x80406e7c, "sin()" },
    { 0x80406e8c, "sin\345\312()" },  /* sin⁻¹() */
    { 0x80406ea4, "sinh()" },
    { 0x80406eb4, "sinh\345\312()" },  /* sinh⁻¹() */
    { 0x80406f50, "Solve(,)" },
    { 0x80406f6c, "SolveN()" },
    { 0x80406fb8, "StdDev()" },
    { 0x80406fd0, "StdDev_\346Q()" },  /* StdDev_σ() */
    { 0x80407090, "Sum()" },
    { 0x804070ac, "t()" },
    { 0x804070bc, "tan()" },
    { 0x804070cc, "tan\345\312()" },  /* tan⁻¹() */
    { 0x804070ec, "tanh()" },
    { 0x804070fc, "tanh\345\312()" },  /* tanh⁻¹() */
    { 0x80407114, "tCD(,,)" },
    { 0x80407150, "tPD(,)" },
    { 0x80407164, "Trn()" },
    { 0x804071a4, "UnitV()" },
    { 0x804071cc, "Variance()" },
    { 0x804071e8, "Variance_\346Q\345\302()" },  /* Variance_σ²() */
    { 0x804072d4, "\206()" },  /* √() */
    { 0x804072e0, "\345\337\206()" },  /* ³√() */
    { 0x804072ec, "\265^()" },  /* ⏨^() */
    { 0x804072fc, "{}" },
    { 0x804e5615, "!" },
    { 0x804e5641, "\020" },  /* ≤ */
    { 0x804e564d, "\022" },  /* ≥ */
    { 0x804e585e, "\042" },
    { 0x804e5862, "$" },
    { 0x804e586a, "(" },
    { 0x804e5872, "," },
    { 0x804e588e, ":" },
    { 0x804e58d0, "[" },
    { 0x804e58d4, "]" },
    { 0x804e5910, "{" },
    { 0x804e5914, "}" },
    { 0x804e5935, "\207" },  /* (-) */
    { 0x804e5937, "\345\261" },  /* P */
    { 0x804e5941, "\345\302" },  /* ² */
    { 0x804e5944, "\214" },  /* °'" */
    { 0x804e5984, "\345\312" },  /* ⁻¹ */
    { 0x804e59fd, "\345\335\206" },  /* ˣ√ */
    { 0x804e5a07, "\273" },  /* ⌟ */
    { 0x804e5a3d, "\313" },  /* x̂ */
    { 0x804e5a3f, "\314" },  /* ŷ */
    { 0x804e5a4a, "\346O" },  /* π */
    { 0x804e5a51, "Rnd" },
    { 0x804e5cfe, "\177P" },  /* i */
    { 0x804e5d06, "\345CList" },  /* ΔList */
    { 0x804e5d10, "\177T" },  /* ∠ */
    { 0x804e5d1e, "\346\236" },  /* ▸ */
    { 0x804e5d21, "Sim Coef" },
    { 0x804e5d2a, "Ply Coef" },
    { 0x804e5d33, "Sim Result" },
    { 0x804e5d3e, "Ply Result" },
    { 0x804e5d7c, "Q\345\321" },  /* Q₁ */
    { 0x804e5d80, "Q\345\323" },  /* Q₃ */
    { 0x804e5d84, "x\345\321" },  /* x₁ */
    { 0x804e5d88, "y\345\321" },  /* y₁ */
    { 0x804e5d8c, "x\345\322" },  /* x₂ */
    { 0x804e5d90, "y\345\322" },  /* y₂ */
    { 0x804e5d94, "x\345\323" },  /* x₃ */
    { 0x804e5d98, "y\345\323" },  /* y₃ */
    { 0x804e5df8, "F Result" },
    { 0x804e5e17, "R Result" },
    { 0x804e5e3e, "\346\236Simp" },  /* ▸Simp */
    { 0x804e5ef4, "Fa" },
    { 0x804e5f2d, "Fb" },
    { 0x804e5f44, "Adf" },
    { 0x804e5f48, "Edf" },
    { 0x804e5f4f, "SSa" },
    { 0x804e5f53, "MSa" },
    { 0x804e5f57, "SSe" },
    { 0x804e5f5f, "Fab" },
    { 0x804e5f63, "Bdf" },
    { 0x804e5f67, "ABdf" },
    { 0x804e5f6c, "pa" },
    { 0x804e5f6f, "pb" },
    { 0x804e5f72, "pab" },
    { 0x804e5fbf, "\345\263t" },  /* xt */
    { 0x804e5fc3, "\345\264t" },  /* yt */
    { 0x804e5fca, "SSb" },
    { 0x804e5fce, "SSab" },
    { 0x804e5fd3, "MSb" },
    { 0x804e5fd7, "MSab" },
    { 0x804e665f, "\346\236DMS" },  /* ▸DMS */
    { 0x804e6665, "\346\236a+b\177P" },  /* ▸a+bi */
    { 0x804e666d, "\346\236r\177T\346G" },  /* ▸r∠θ */
    { 0x804e6b93, "x1InvN" },
    { 0x804e6b9a, "x2InvN" },
    { 0x804e6bc0, "zLow" },
    { 0x804e6bc5, "zUp" },
    { 0x804e6bc9, "tLow" },
    { 0x804e6bce, "tUp" },
    { 0x804e7091, "[ns]" },
    { 0x804e7096, "[\346Ks]" },  /* [μs] */
    { 0x804e709c, "[ms]" },
    { 0x804e70a1, "[s]" },
    { 0x804e70a5, "[min]" },
    { 0x804e70ab, "[h]" },
    { 0x804e70af, "[day]" },
    { 0x804e70b5, "[week]" },
    { 0x804e70bc, "[yr]" },
    { 0x804e70c1, "[s-yr]" },
    { 0x804e70c8, "[t-yr]" },
    { 0x804e70cf, "[\234C]" },  /* [°C] */
    { 0x804e70d4, "[K]" },
    { 0x804e70d8, "[\234F]" },  /* [°F] */
    { 0x804e70dd, "[\234R]" },  /* [°R] */
    { 0x804e70e2, "[u]" },
    { 0x804e70e6, "[g]" },
    { 0x804e70ea, "[kg]" },
    { 0x804e70ef, "[lb]" },
    { 0x804e70f4, "[oz]" },
    { 0x804e70f9, "[slug]" },
    { 0x804e7100, "[ton(short)]" },
    { 0x804e710d, "[ton(long)]" },
    { 0x804e7119, "[mton]" },
    { 0x804e7120, "[l-atm]" },
    { 0x804e7128, "[ft\346\252lbf]" },  /* [ft·lbf] */
    { 0x804e7132, "[cal\347I\347T]" },  /* [cal_IT] */
    { 0x804e713c, "[cal\347t\347h]" },  /* [cal_th] */
    { 0x804e7146, "[Btu]" },
    { 0x804e714c, "[kW\346\252h]" },  /* [kW·h] */
    { 0x804e7154, "[kgf\346\252m]" },  /* [kgf·m] */
    { 0x804e715d, "[Pa]" },
    { 0x804e7162, "[kPa]" },
    { 0x804e7168, "[bar]" },
    { 0x804e716e, "[mmH\345\322O]" },  /* [mmH₂O] */
    { 0x804e7177, "[mmHg]" },
    { 0x804e717e, "[inH\345\322O]" },  /* [inH₂O] */
    { 0x804e7187, "[inHg]" },
    { 0x804e718e, "[lbf/in\345\302]" },  /* [lbf/in²] */
    { 0x804e7199, "[kgf/cm\345\302]" },  /* [kgf/cm²] */
    { 0x804e71a4, "[atm]" },
    { 0x804e71aa, "[dyne]" },
    { 0x804e71b1, "[N]" },
    { 0x804e71b5, "[kgf]" },
    { 0x804e71bb, "[lbf]" },
    { 0x804e71c1, "[tonf]" },
    { 0x804e7264, "[fm]" },
    { 0x804e7269, "[mm]" },
    { 0x804e726e, "[cm]" },
    { 0x804e7273, "[m]" },
    { 0x804e7277, "[km]" },
    { 0x804e727c, "[Mil]" },
    { 0x804e7282, "[in]" },
    { 0x804e7287, "[ft]" },
    { 0x804e728c, "[yd]" },
    { 0x804e7291, "[fath]" },
    { 0x804e7298, "[rd]" },
    { 0x804e729d, "[mile]" },
    { 0x804e72a4, "[n mile]" },
    { 0x804e72ad, "[acre]" },
    { 0x804e72b4, "[ha]" },
    { 0x804e72b9, "[cm\345\302]" },  /* [cm²] */
    { 0x804e72c0, "[m\345\302]" },  /* [m²] */
    { 0x804e72c6, "[km\345\302]" },  /* [km²] */
    { 0x804e72cd, "[in\345\302]" },  /* [in²] */
    { 0x804e72d4, "[ft\345\302]" },  /* [ft²] */
    { 0x804e72db, "[yd\345\302]" },  /* [yd²] */
    { 0x804e72e2, "[mile\345\302]" },  /* [mile²] */
    { 0x804e72eb, "[m/s]" },
    { 0x804e72f1, "[km/h]" },
    { 0x804e72f8, "[ft/s]" },
    { 0x804e72ff, "[mile/h]" },
    { 0x804e7308, "[knot]" },
    { 0x804e730f, "[mL]" },
    { 0x804e7314, "[L]" },
    { 0x804e7318, "[tsp]" },
    { 0x804e731e, "[cm\345\303]" },  /* [cm³] */
    { 0x804e7325, "[m\345\303]" },  /* [m³] */
    { 0x804e732b, "[tbsp]" },
    { 0x804e7332, "[in\345\303]" },  /* [in³] */
    { 0x804e7339, "[ft\345\303]" },  /* [ft³] */
    { 0x804e7340, "[fl_oz(UK)]" },
    { 0x804e734c, "[fl_oz(US)]" },
    { 0x804e7358, "[cup]" },
    { 0x804e735e, "[pt]" },
    { 0x804e7363, "[qt]" },
    { 0x804e7368, "[gal(US)]" },
    { 0x804e7372, "[gal(UK)]" },
    { 0x804e737c, "[\346Km]" },  /* [μm] */
    { 0x804e7382, "[mg]" },
    { 0x804e7387, "[\345\006]" },  /* [Å] */
    { 0x804e738c, "[AU]" },
    { 0x804e7391, "[l.y.]" },
    { 0x804e7398, "[pc]" },
    { 0x804e739d, "[ft\346\252lbf/s]" },  /* [ft·lbf/s] */
    { 0x804e73a9, "[cal\347t\347h/s]" },  /* [cal_th/s] */
    { 0x804e73b5, "[hp]" },
    { 0x804e73ba, "[Btu/min]" },
    { 0x804e73c4, "[W]" },
    { 0x804e73c8, "[eV]" },
    { 0x804e73cd, "[erg]" },
    { 0x804e73d3, "[J]" },
    { 0x804e73d7, "[cal\345\321\345\325]" },  /* [cal₁₅] */
    { 0x804e73e1, "[kcal\345\321\345\325]" },  /* [kcal₁₅] */
    { 0x804e73ec, "[kcal\347t\347h]" },  /* [kcal_th] */
    { 0x804e73f7, "[kcal\347I\347T]" },  /* [kcal_IT] */
};

char const *os_name50(uint32_t addr)
{
    int lo = 0, hi = (int)(sizeof names / sizeof *names) - 1;
    while(lo <= hi) {
        int m = (lo + hi) / 2;
        if(names[m].addr == addr) return names[m].s;
        if(names[m].addr < addr) lo = m + 1;
        else hi = m - 1;
    }
    return "?";
}
#endif
