/* CRI CFT: the conversions that are left in this build: ARGB8888 macroblocks to a 32-bit Z buffer, the colour tables of SFX, and
 * copies of an alpha picture into the alpha bytes of another. Decoded macroblocks lie column by column. */
#include "dw4/cri/cft.h"

/* the bytes of a macroblock of 16 x 16 pixels: 32-bit, and YCC 4:2:0, whose 256 luminances come first */
#define MB_ARGB8888_SIZE 1024
#define MB_YCC420_SIZE 384

/* YCC to RGB by ITU-R BT.601, in 1/64: 1.164, 2.017, 0.392, 0.813 and 1.596 */
#define Y_TO_RGB 74.496f
#define CB_TO_B 129.088f
#define CB_TO_G (-25.088f)
#define CR_TO_G (-52.032f)
#define CR_TO_R 102.144f

/* A picture in macroblocks. Its lower half is the alpha of the upper one. */
typedef struct CftPlane {
    unsigned char *base;
    int width;
    int height;
} CftPlane;

/* The ARGB8888 picture the alpha goes to. */
typedef struct CftArgbBuf {
    unsigned char *base;
    int width;
    int height;
    int stride;         /* bytes from line to line */
} CftArgbBuf;

static char *cftcom_function_name = "This CFT function doesn't support the function to get own name";
static int cftcom_optimize_speed = 0;
static int cft_max_alpha = 0;
/* The table for movies whose colours need adjusting (SFX_SetColAdj). */
static CftColTbl cftcoladjtbl = {
    {
#define Y(v) {v, v, v, 0x2000}
        Y(0), Y(64), Y(192), Y(256), Y(384), Y(448), Y(576), Y(640), Y(768), Y(832), Y(960), Y(1024), Y(1152),
        Y(1216), Y(1344), Y(1408), Y(1536), Y(1536), Y(1600), Y(1600), Y(1664), Y(1664), Y(1728), Y(1728), Y(1792),
        Y(1792), Y(1856), Y(1856), Y(1920), Y(1920), Y(1984), Y(1984), Y(2048), Y(2048), Y(2112), Y(2112), Y(2176),
        Y(2176), Y(2240), Y(2240), Y(2304), Y(2304), Y(2368), Y(2368), Y(2432), Y(2432), Y(2496), Y(2496), Y(2560),
        Y(2560), Y(2624), Y(2624), Y(2688), Y(2688), Y(2752), Y(2752), Y(2816), Y(2816), Y(2880), Y(2880), Y(2944),
        Y(2944), Y(3008), Y(3008), Y(3072), Y(3072), Y(3136), Y(3136), Y(3200), Y(3200), Y(3264), Y(3264), Y(3328),
        Y(3328), Y(3392), Y(3392), Y(3456), Y(3456), Y(3520), Y(3520), Y(3584), Y(3584), Y(3648), Y(3648), Y(3712),
        Y(3712), Y(3776), Y(3776), Y(3840), Y(3840), Y(3904), Y(3904), Y(3968), Y(3968), Y(4032), Y(4032), Y(4096),
        Y(4096), Y(4160), Y(4160), Y(4224), Y(4224), Y(4288), Y(4288), Y(4352), Y(4352), Y(4416), Y(4416), Y(4480),
        Y(4480), Y(4544), Y(4544), Y(4608), Y(4608), Y(4672), Y(4672), Y(4736), Y(4736), Y(4800), Y(4800), Y(4864),
        Y(4864), Y(4928), Y(4928), Y(4992), Y(4992), Y(5056), Y(5056), Y(5120), Y(5120), Y(5184), Y(5184), Y(5248),
        Y(5248), Y(5312), Y(5312), Y(5376), Y(5376), Y(5440), Y(5440), Y(5504), Y(5504), Y(5568), Y(5568), Y(5632),
        Y(5632), Y(5696), Y(5696), Y(5760), Y(5760), Y(5824), Y(5824), Y(5888), Y(5888), Y(5952), Y(5952), Y(6016),
        Y(6016), Y(6080), Y(6080), Y(6144), Y(6144), Y(6208), Y(6208), Y(6272), Y(6272), Y(6336), Y(6336), Y(6400),
        Y(6400), Y(6464), Y(6464), Y(6528), Y(6528), Y(6592), Y(6592), Y(6656), Y(6720), Y(6784), Y(6848), Y(6912),
        Y(6976), Y(7040), Y(7104), Y(7168), Y(7232), Y(7296), Y(7360), Y(7424), Y(7488), Y(7552), Y(7616), Y(7680),
        Y(7808), Y(7936), Y(8064), Y(8192), Y(8320), Y(8448), Y(8576), Y(8704), Y(8832), Y(8960), Y(9088), Y(9216),
        Y(9344), Y(9472), Y(9600), Y(9728), Y(9856), Y(9984), Y(10112), Y(10240), Y(10368), Y(10496), Y(10624),
        Y(10752), Y(10880), Y(11008), Y(11136), Y(11264), Y(11392), Y(11520), Y(11648), Y(11776), Y(11904), Y(12032),
        Y(12160), Y(12288), Y(12416), Y(12544), Y(12672), Y(12800), Y(12928), Y(13056), Y(13184), Y(13312), Y(13440),
        Y(13568), Y(13696), Y(13824), Y(13952), Y(14080), Y(14208), Y(14336), Y(14464), Y(14592), Y(14720), Y(14848),
        Y(14976), Y(15104), Y(15232), Y(15360), Y(15488), Y(15616), Y(15744)
#undef Y
    },
    {
#define C(r, g, b) {r, g, b, 0}
        C(20, 2733, -14186), C(20, 2711, -14075), C(20, 2690, -13965), C(20, 2668, -13854), C(20, 2647, -13743),
        C(19, 2626, -13632), C(19, 2604, -13521), C(19, 2562, -13300), C(19, 2540, -13189), C(19, 2519, -13078),
        C(18, 2498, -12967), C(18, 2476, -12856), C(18, 2455, -12745), C(18, 2412, -12524), C(18, 2391, -12413),
        C(18, 2370, -12302), C(17, 2348, -12191), C(17, 2327, -12080), C(17, 2306, -11970), C(17, 2284, -11859),
        C(17, 2242, -11637), C(16, 2220, -11526), C(16, 2199, -11415), C(16, 2177, -11304), C(16, 2156, -11194),
        C(16, 2135, -11083), C(15, 2092, -10861), C(15, 2071, -10750), C(15, 2049, -10639), C(15, 2028, -10529),
        C(15, 2007, -10418), C(15, 1985, -10307), C(15, 1964, -10196), C(14, 1921, -9974), C(14, 1900, -9864),
        C(14, 1879, -9753), C(14, 1857, -9642), C(14, 1836, -9531), C(13, 1815, -9420), C(13, 1772, -9199),
        C(13, 1751, -9088), C(13, 1729, -8977), C(13, 1708, -8866), C(12, 1686, -8755), C(12, 1665, -8644),
        C(12, 1644, -8534), C(12, 1601, -8312), C(12, 1580, -8201), C(12, 1558, -8090), C(11, 1537, -7979),
        C(11, 1516, -7869), C(11, 1494, -7758), C(11, 1452, -7536), C(11, 1430, -7425), C(10, 1409, -7314),
        C(10, 1388, -7203), C(10, 1366, -7093), C(10, 1345, -6982), C(10, 1324, -6871), C(9, 1281, -6649),
        C(9, 1260, -6538), C(9, 1238, -6428), C(9, 1217, -6317), C(9, 1195, -6206), C(9, 1174, -6095),
        C(8, 1131, -5873), C(8, 1110, -5763), C(8, 1089, -5652), C(8, 1067, -5541), C(8, 1046, -5430),
        C(8, 1025, -5319), C(7, 1003, -5208), C(7, 961, -4987), C(7, 939, -4876), C(7, 918, -4765), C(7, 897, -4654),
        C(6, 875, -4543), C(6, 854, -4433), C(6, 811, -4211), C(6, 790, -4100), C(6, 769, -3989), C(6, 747, -3878),
        C(5, 726, -3767), C(5, 704, -3657), C(5, 683, -3546), C(5, 640, -3324), C(5, 619, -3213), C(4, 598, -3102),
        C(4, 576, -2992), C(4, 555, -2881), C(4, 534, -2770), C(4, 491, -2548), C(3, 470, -2437), C(3, 448, -2327),
        C(3, 427, -2216), C(3, 406, -2105), C(3, 384, -1994), C(3, 363, -1883), C(2, 320, -1662), C(2, 299, -1551),
        C(2, 278, -1440), C(2, 256, -1329), C(2, 235, -1218), C(2, 213, -1107), C(1, 171, -886), C(1, 149, -775),
        C(1, 149, -775), C(1, 149, -775), C(1, 128, -664), C(1, 128, -664), C(1, 128, -664), C(1, 107, -553),
        C(1, 107, -553), C(1, 107, -553), C(1, 85, -442), C(1, 85, -442), C(1, 85, -442), C(0, 64, -332),
        C(0, 64, -332), C(0, 64, -332), C(0, 43, -221), C(0, 43, -221), C(0, 43, -221), C(0, 21, -110),
        C(0, 21, -110), C(0, 21, -110), C(0, 0, 0), C(0, 0, 0), C(0, 0, 0), C(0, 0, 0), C(0, 0, 0), C(0, -20, 111),
        C(0, -20, 111), C(0, -20, 111), C(0, -42, 222), C(0, -42, 222), C(0, -42, 222), C(0, -63, 333),
        C(0, -63, 333), C(0, -63, 333), C(0, -84, 443), C(0, -84, 443), C(0, -84, 443), C(0, -106, 554),
        C(0, -106, 554), C(0, -106, 554), C(0, -127, 665), C(0, -127, 665), C(0, -127, 665), C(0, -148, 776),
        C(0, -148, 776), C(0, -148, 776), C(0, -170, 887), C(0, -191, 998), C(-1, -212, 1108), C(-1, -234, 1219),
        C(-1, -255, 1330), C(-1, -277, 1441), C(-1, -298, 1552), C(-2, -341, 1773), C(-2, -362, 1884),
        C(-2, -383, 1995), C(-2, -405, 2106), C(-2, -426, 2217), C(-2, -447, 2328), C(-3, -490, 2549),
        C(-3, -511, 2660), C(-3, -533, 2771), C(-3, -554, 2882), C(-3, -575, 2993), C(-3, -597, 3103),
        C(-4, -618, 3214), C(-4, -661, 3436), C(-4, -682, 3547), C(-4, -703, 3658), C(-4, -725, 3768),
        C(-5, -746, 3879), C(-5, -768, 3990), C(-5, -810, 4212), C(-5, -832, 4323), C(-5, -853, 4434),
        C(-5, -874, 4544), C(-6, -896, 4655), C(-6, -917, 4766), C(-6, -938, 4877), C(-6, -981, 5099),
        C(-6, -1002, 5209), C(-7, -1024, 5320), C(-7, -1045, 5431), C(-7, -1066, 5542), C(-7, -1088, 5653),
        C(-7, -1130, 5874), C(-8, -1152, 5985), C(-8, -1173, 6096), C(-8, -1194, 6207), C(-8, -1216, 6318),
        C(-8, -1237, 6429), C(-8, -1259, 6539), C(-9, -1301, 6761), C(-9, -1323, 6872), C(-9, -1344, 6983),
        C(-9, -1365, 7094), C(-9, -1387, 7204), C(-9, -1408, 7315), C(-10, -1451, 7537), C(-10, -1472, 7648),
        C(-10, -1493, 7759), C(-10, -1515, 7870), C(-10, -1536, 7980), C(-11, -1557, 8091), C(-11, -1600, 8313),
        C(-11, -1621, 8424), C(-11, -1643, 8535), C(-11, -1664, 8645), C(-11, -1685, 8756), C(-12, -1707, 8867),
        C(-12, -1728, 8978), C(-12, -1771, 9200), C(-12, -1792, 9310), C(-12, -1814, 9421), C(-13, -1835, 9532),
        C(-13, -1856, 9643), C(-13, -1878, 9754), C(-13, -1920, 9975), C(-13, -1942, 10086), C(-14, -1963, 10197),
        C(-14, -1984, 10308), C(-14, -2006, 10419), C(-14, -2027, 10530), C(-14, -2048, 10640), C(-14, -2091, 10862),
        C(-15, -2112, 10973), C(-15, -2134, 11084), C(-15, -2155, 11195), C(-15, -2176, 11305), C(-15, -2198, 11416),
        C(-16, -2241, 11638), C(-16, -2262, 11749), C(-16, -2283, 11860), C(-16, -2305, 11971), C(-16, -2326, 12081),
        C(-16, -2347, 12192), C(-17, -2369, 12303), C(-17, -2411, 12525), C(-17, -2433, 12636), C(-17, -2454, 12746),
        C(-17, -2475, 12857), C(-17, -2497, 12968), C(-18, -2518, 13079), C(-18, -2561, 13301), C(-18, -2582, 13411),
        C(-18, -2603, 13522), C(-18, -2625, 13633), C(-19, -2646, 13744), C(-19, -2667, 13855), C(-19, -2710, 14076)
    },
    {
        C(-11186, 5733, 50), C(-11098, 5688, 50), C(-11011, 5643, 49), C(-10924, 5599, 49), C(-10836, 5554, 48),
        C(-10749, 5509, 48), C(-10661, 5464, 48), C(-10487, 5375, 47), C(-10399, 5330, 46), C(-10312, 5285, 46),
        C(-10224, 5240, 46), C(-10137, 5195, 45), C(-10050, 5151, 45), C(-9875, 5061, 44), C(-9788, 5016, 44),
        C(-9700, 4972, 43), C(-9613, 4927, 43), C(-9525, 4882, 43), C(-9438, 4837, 42), C(-9351, 4792, 42),
        C(-9176, 4703, 41), C(-9088, 4658, 41), C(-9001, 4613, 40), C(-8914, 4568, 40), C(-8826, 4524, 39),
        C(-8739, 4479, 39), C(-8564, 4389, 38), C(-8477, 4344, 38), C(-8389, 4300, 37), C(-8302, 4255, 37),
        C(-8214, 4210, 37), C(-8127, 4165, 36), C(-8040, 4121, 36), C(-7865, 4031, 35), C(-7777, 3986, 35),
        C(-7690, 3941, 34), C(-7603, 3897, 34), C(-7515, 3852, 34), C(-7428, 3807, 33), C(-7253, 3717, 32),
        C(-7166, 3673, 32), C(-7078, 3628, 32), C(-6991, 3583, 31), C(-6903, 3538, 31), C(-6816, 3494, 30),
        C(-6729, 3449, 30), C(-6554, 3359, 29), C(-6466, 3314, 29), C(-6379, 3270, 28), C(-6292, 3225, 28),
        C(-6204, 3180, 28), C(-6117, 3135, 27), C(-5942, 3046, 27), C(-5855, 3001, 26), C(-5767, 2956, 26),
        C(-5680, 2911, 25), C(-5592, 2866, 25), C(-5505, 2822, 25), C(-5418, 2777, 24), C(-5243, 2687, 23),
        C(-5155, 2643, 23), C(-5068, 2598, 23), C(-4981, 2553, 22), C(-4893, 2508, 22), C(-4806, 2463, 21),
        C(-4631, 2374, 21), C(-4544, 2329, 20), C(-4456, 2284, 20), C(-4369, 2239, 20), C(-4281, 2195, 19),
        C(-4194, 2150, 19), C(-4107, 2105, 18), C(-3932, 2015, 18), C(-3844, 1971, 17), C(-3757, 1926, 17),
        C(-3670, 1881, 16), C(-3582, 1836, 16), C(-3495, 1792, 16), C(-3320, 1702, 15), C(-3233, 1657, 14),
        C(-3145, 1612, 14), C(-3058, 1568, 14), C(-2971, 1523, 13), C(-2883, 1478, 13), C(-2796, 1433, 12),
        C(-2621, 1344, 12), C(-2534, 1299, 11), C(-2446, 1254, 11), C(-2359, 1209, 11), C(-2271, 1165, 10),
        C(-2184, 1120, 10), C(-2009, 1030, 9), C(-1922, 985, 9), C(-1834, 941, 8), C(-1747, 896, 8), C(-1660, 851, 7),
        C(-1572, 806, 7), C(-1485, 761, 7), C(-1310, 672, 6), C(-1223, 627, 5), C(-1135, 582, 5), C(-1048, 537, 5),
        C(-960, 493, 4), C(-873, 448, 4), C(-698, 358, 3), C(-611, 314, 3), C(-611, 314, 3), C(-611, 314, 3),
        C(-523, 269, 2), C(-523, 269, 2), C(-523, 269, 2), C(-436, 224, 2), C(-436, 224, 2), C(-436, 224, 2),
        C(-349, 179, 2), C(-349, 179, 2), C(-349, 179, 2), C(-261, 134, 1), C(-261, 134, 1), C(-261, 134, 1),
        C(-174, 90, 1), C(-174, 90, 1), C(-174, 90, 1), C(-86, 45, 0), C(-86, 45, 0), C(-86, 45, 0), C(0, 0, 0),
        C(0, 0, 0), C(0, 0, 0), C(0, 0, 0), C(0, 0, 0), C(87, -44, 0), C(87, -44, 0), C(87, -44, 0), C(175, -89, 0),
        C(175, -89, 0), C(175, -89, 0), C(262, -133, 0), C(262, -133, 0), C(262, -133, 0), C(350, -178, -1),
        C(350, -178, -1), C(350, -178, -1), C(437, -223, -1), C(437, -223, -1), C(437, -223, -1), C(524, -268, -1),
        C(524, -268, -1), C(524, -268, -1), C(612, -313, -2), C(612, -313, -2), C(612, -313, -2), C(699, -357, -2),
        C(787, -402, -3), C(874, -447, -3), C(961, -492, -3), C(1049, -536, -4), C(1136, -581, -4), C(1224, -626, -4),
        C(1398, -716, -5), C(1486, -760, -6), C(1573, -805, -6), C(1661, -850, -6), C(1748, -895, -7),
        C(1835, -940, -7), C(2010, -1029, -8), C(2098, -1074, -8), C(2185, -1119, -9), C(2272, -1164, -9),
        C(2360, -1208, -10), C(2447, -1253, -10), C(2535, -1298, -10), C(2709, -1387, -11), C(2797, -1432, -11),
        C(2884, -1477, -12), C(2972, -1522, -12), C(3059, -1567, -13), C(3146, -1611, -13), C(3321, -1701, -14),
        C(3408, -1746, -14), C(3496, -1791, -15), C(3583, -1835, -15), C(3671, -1880, -15), C(3758, -1925, -16),
        C(3845, -1970, -16), C(4020, -2059, -17), C(4108, -2104, -17), C(4195, -2149, -18), C(4282, -2194, -18),
        C(4370, -2238, -19), C(4457, -2283, -19), C(4632, -2373, -20), C(4719, -2418, -20), C(4807, -2462, -20),
        C(4894, -2507, -21), C(4982, -2552, -21), C(5069, -2597, -22), C(5156, -2642, -22), C(5331, -2731, -23),
        C(5419, -2776, -23), C(5506, -2821, -24), C(5593, -2865, -24), C(5681, -2910, -24), C(5768, -2955, -25),
        C(5943, -3045, -26), C(6030, -3089, -26), C(6118, -3134, -26), C(6205, -3179, -27), C(6293, -3224, -27),
        C(6380, -3269, -27), C(6555, -3358, -28), C(6642, -3403, -29), C(6730, -3448, -29), C(6817, -3493, -29),
        C(6904, -3537, -30), C(6992, -3582, -30), C(7079, -3627, -31), C(7254, -3716, -31), C(7341, -3761, -32),
        C(7429, -3806, -32), C(7516, -3851, -33), C(7604, -3896, -33), C(7691, -3940, -33), C(7866, -4030, -34),
        C(7953, -4075, -35), C(8041, -4120, -35), C(8128, -4164, -35), C(8215, -4209, -36), C(8303, -4254, -36),
        C(8390, -4299, -36), C(8565, -4388, -37), C(8652, -4433, -38), C(8740, -4478, -38), C(8827, -4523, -38),
        C(8915, -4567, -39), C(9002, -4612, -39), C(9177, -4702, -40), C(9264, -4747, -40), C(9352, -4791, -41),
        C(9439, -4836, -41), C(9526, -4881, -42), C(9614, -4926, -42), C(9701, -4971, -42), C(9876, -5060, -43),
        C(9963, -5105, -43), C(10051, -5150, -44), C(10138, -5194, -44), C(10225, -5239, -45), C(10313, -5284, -45),
        C(10488, -5374, -46), C(10575, -5418, -46), C(10662, -5463, -47), C(10750, -5508, -47), C(10837, -5553, -47),
        C(10925, -5598, -48), C(11099, -5687, -49)
#undef C
    }
};
static char *volatile cft_version_ptr;

int *cft_GetMaxAlphaPtr(void);

void CFT_SetFunctionName(char *name)
{
    cftcom_function_name = name;
}

char *CFT_GetFunctionName(void)
{
    return cftcom_function_name;
}

void CFT_SetOptimizeSpeed(int value)
{
    cftcom_optimize_speed = value;
}

int CFT_GetOptimizeSpeed(void)
{
    return cftcom_optimize_speed;
}

/* 128 is the PS2's opaque. */
void CFT_Init(void)
{
    cft_version_ptr = "\nCRI CFT/PS2EE Ver.1.57 Build:Oct  6 2004 11:36:30\n\0Append: GCC2096 SCE2810\n";
    *cft_GetMaxAlphaPtr() = 0;
    CFT_SetMaxAlpha(128);
}

const char cft_blanks[] = "                                                            "; /* nothing reads it */

void CFT_Finish(void)
{
}

int *cft_GetMaxAlphaPtr(void)
{
    return &cft_max_alpha;
}

void CFT_SetMaxAlpha(int max)
{
    *cft_GetMaxAlphaPtr() = max;
}

int CFT_GetMaxAlpha(void)
{
    return *cft_GetMaxAlphaPtr();
}

/* From here to CFT_Ycc420mbToZ32 the names of conversions this build does not contain, all empty: from planes (pln) or macroblocks (mb)
 * to the format behind "To". SFX calls the first when it starts, and the two from planes to Z16 and Z32 for a depth picture whose
 * source is in planes, which then stays as it was. Nothing calls the others. */
void CFT_Ycc420plnToArgb8888Init(void)
{
}

void CFT_Ycc420plnToYcc422pix2(void)
{
}

void CFT_Ycc420plnToY84C44(void)
{
}

void CFT_InitYcc420mbToArgb8888(void)
{
}

void CFT_Ycc420mbToYcc422pix2(void)
{
}

void CFT_Argb420ToArgb8(void)
{
}

void CFT_Ycc420plnToA3V(void)
{
}

void CFT_Ycc420plnToA256V(void)
{
}

void CFT_Ycc420plnToZ16(CftYccPln *src, CftImage *img, int *table)
{
}

void CFT_Ycc420plnToZ32(CftYccPln *src, CftImage *img, int *table)
{
}

void CFT_Ycc420mbToZ32(void)
{
}

/* One line of a macroblock: the first byte of each pixel through the table, to 16 pixels of the output. */
#define CFT_ROW(o, s, t)            \
    (o)[0] = (t)[(s)[0]];           \
    (o)[1] = (t)[(s)[4]];           \
    (o)[2] = (t)[(s)[8]];           \
    (o)[3] = (t)[(s)[12]];          \
    (o)[4] = (t)[(s)[16]];          \
    (o)[5] = (t)[(s)[20]];          \
    (o)[6] = (t)[(s)[24]];          \
    (o)[7] = (t)[(s)[28]];          \
    (o)[8] = (t)[(s)[32]];          \
    (o)[9] = (t)[(s)[36]];          \
    (o)[10] = (t)[(s)[40]];         \
    (o)[11] = (t)[(s)[44]];         \
    (o)[12] = (t)[(s)[48]];         \
    (o)[13] = (t)[(s)[52]];         \
    (o)[14] = (t)[(s)[56]];         \
    (o)[15] = (t)[(s)[60]];         \
    (s) += 64;                      \
    (o) += img->stride;

/* The lower half of the frame, whose luminance is a depth, as a Z buffer. */
void CFT_Argb8888mbToZ32(CftArgb8888mb *src, CftImage *img, int *table)
{
    int cols = img->width / 16;
    int rows = img->height / 16;
    unsigned char *luma = (unsigned char *)src->addr;
    int *column = img->base;
    int col, mb;
    int *out;

    for (col = 0; col < cols; col++) {
        out = column;
        luma += rows * MB_ARGB8888_SIZE; /* the upper half of the frame */
        for (mb = 0; mb < rows; mb++) {
            /* a macroblock: 16 rows of 16 pixels, each through the table */
            CFT_ROW(out, luma, table)
            CFT_ROW(out, luma, table)
            CFT_ROW(out, luma, table)
            CFT_ROW(out, luma, table)
            CFT_ROW(out, luma, table)
            CFT_ROW(out, luma, table)
            CFT_ROW(out, luma, table)
            CFT_ROW(out, luma, table)
            CFT_ROW(out, luma, table)
            CFT_ROW(out, luma, table)
            CFT_ROW(out, luma, table)
            CFT_ROW(out, luma, table)
            CFT_ROW(out, luma, table)
            CFT_ROW(out, luma, table)
            CFT_ROW(out, luma, table)
            CFT_ROW(out, luma, table)
        }
        column += 16;
    }
}

#define CLAMP255(f) ((f) < 0.0f ? 0.0f : (255.0f < (f) ? 255.0f : (f)))

/* The colour table with an alpha by the luminance (SfxaPrm): none up to lo and full from hi on, or the other way round with mode
 * 1, where white is transparent. Between them it changes evenly. All values are in 1/64. */
void CFT_MakeArgb8888AlpLumiTbl(int mode, int lo, int hi, CftColTbl *t)
{
    int max;
    int i;
    short y;
    short cbToG, cbToB, crToR, crToG;
    float chroma;
    float scale;
    int range;
    CftEntry *yTbl;
    CftEntry *cbTbl;
    CftEntry *crTbl;

    max = CFT_GetMaxAlpha();
    i = 0;
    yTbl = t->y;
    cbTbl = t->cb;
    crTbl = t->cr;
    for (; i < 256; i++) {
        y = (int)((float)(i - 16) * Y_TO_RGB + 0.5f);
        chroma = (float)(i - 128);
        cbToB = (int)(chroma * CB_TO_B + 0.5f);
        cbToG = (int)(chroma * CB_TO_G + 0.5f);
        crToG = (int)(chroma * CR_TO_G + 0.5f);
        crToR = (int)(chroma * CR_TO_R + 0.5f);
        yTbl[i].b = y;
        yTbl[i].g = y;
        yTbl[i].r = y;
        cbTbl[i].b = cbToB;
        cbTbl[i].g = cbToG;
        cbTbl[i].r = 0;
        cbTbl[i].a = 0;
        crTbl[i].g = crToG;
        crTbl[i].r = crToR;
        crTbl[i].b = 0;
        crTbl[i].a = 0;
    }
    range = hi - lo;
    scale = (float)max / (float)range;
    if (mode == 1) /* white is transparent */ {
        for (i = 0; i < 256; i++) {
            if (i < lo) {
                yTbl[i].a = max << 6;
            } else if (hi < i) {
                yTbl[i].a = 0;
            } else {
                yTbl[i].a = (int)((float)(range - (i - lo)) * scale) << 6;
            }
        }
    } else {
        for (i = 0; i < 256; i++) {
            if (i < lo) {
                yTbl[i].a = 0;
            } else if (hi < i) {
                yTbl[i].a = max << 6;
            } else {
                yTbl[i].a = (int)((float)(i - lo) * scale) << 6;
            }
        }
    }
}

/* The colour table for three levels of alpha in the luminance: below 9 alpha0; to 133 alpha1, with the brightness rising from 16
 * to 126; above it alpha2, with the brightness falling from 141 to 251. All values are in 1/64. A bug of the original: alpha0 is
 * not scaled as the others, so it is nearly 0 always. */
void CFT_MakeArgb8888Alp3110Tbl(CftColTbl *t, unsigned char alpha0, unsigned char alpha1, unsigned char alpha2)
{
    int i;
    float chroma;
    float lumi;
    short bright;
    CftEntry *yTbl;
    CftEntry *cbTbl;
    CftEntry *crTbl;

    yTbl = t->y;
    cbTbl = t->cb;
    crTbl = t->cr;
    for (i = 0; i < 256; i++) {
        chroma = (float)(i - 128);
        cbTbl[i].r = 0;
        cbTbl[i].b = (int)(chroma * CB_TO_B + 0.5f);
        cbTbl[i].g = (int)(chroma * CB_TO_G + 0.5f);
        cbTbl[i].a = 0;
        crTbl[i].g = (int)(chroma * CR_TO_G + 0.5f);
        crTbl[i].r = (int)(chroma * CR_TO_R + 0.5f);
        crTbl[i].b = 0;
        crTbl[i].a = 0;
    }
    for (i = 0; i < 9; i++) {
        yTbl[i].b = 0;
        yTbl[i].g = 0;
        yTbl[i].r = 0;
        yTbl[i].a = alpha0;
    }
    for (i = 9; i < 134; i++) {
        lumi = (float)i - 16.0f;
        bright = (int)(CLAMP255(lumi) * 64.0f * (255.0f / 110.0f) + 0.5f);
        yTbl[i].a = alpha1 << 6;
        yTbl[i].b = bright;
        yTbl[i].g = bright;
        yTbl[i].r = bright;
    }
    for (i = 134; i < 256; i++) {
        lumi = 251.0f - (float)i;
        bright = (int)(CLAMP255(lumi) * 64.0f * (255.0f / 110.0f) + 0.5f);
        yTbl[i].a = alpha2 << 6;
        yTbl[i].b = bright;
        yTbl[i].g = bright;
        yTbl[i].r = bright;
    }
}

/* The same with other limits: the picture's 256 luminances hold three layers, 0 to 47 one with alpha0, 48 to 129 one with alpha1
 * and 130 to 255 one with alpha2, whose brightness falls as the luminance rises. The third has more steps than the second here.
 * All values are in 1/64, but alpha0 is not scaled here either. Cb and Cr get the colour matrix of BT.601 (1.596, 0.813, 0.392,
 * 2.017). */
void CFT_MakeArgb8888Alp3211Tbl(CftColTbl *t, unsigned char alpha0, unsigned char alpha1, unsigned char alpha2)
{
    int i;
    float chroma;
    float lumi;
    short bright;
    CftEntry *yTbl;
    CftEntry *cbTbl;
    CftEntry *crTbl;

    yTbl = t->y;
    cbTbl = t->cb;
    crTbl = t->cr;
    for (i = 0; i < 256; i++) {
        chroma = (float)(i - 128);
        cbTbl[i].r = 0;
        cbTbl[i].b = (int)(chroma * CB_TO_B + 0.5f);
        cbTbl[i].g = (int)(chroma * CB_TO_G + 0.5f);
        cbTbl[i].a = 0;
        crTbl[i].g = (int)(chroma * CR_TO_G + 0.5f);
        crTbl[i].r = (int)(chroma * CR_TO_R + 0.5f);
        crTbl[i].b = 0;
        crTbl[i].a = 0;
    }
    bright = -1160; /* -18, a little below black */
    for (i = 0; i < 48; i++) {
        yTbl[i].b = bright;
        yTbl[i].g = bright;
        yTbl[i].r = bright;
        yTbl[i].a = alpha0;
    }
    for (i = 48; i < 130; i++) {
        lumi = (float)i - 68.0f; /* black at 68, white at 123 */
        bright = (int)(CLAMP255(lumi) * 64.0f * (255.0f / 55.0f) + 0.5f);
        yTbl[i].a = alpha1 << 6;
        yTbl[i].b = bright;
        yTbl[i].g = bright;
        yTbl[i].r = bright;
    }
    for (i = 130; i < 256; i++) {
        lumi = 247.0f - (float)i; /* white at 136, black at 247 */
        bright = (int)(CLAMP255(lumi) * 64.0f * (255.0f / 111.0f) + 0.5f);
        yTbl[i].a = alpha2 << 6;
        yTbl[i].b = bright;
        yTbl[i].g = bright;
        yTbl[i].r = bright;
    }
}

/* Empty in this build, though SFX calls it when it needs the colour table for YCC 4:2:2 pictures: that table stays as it was. */
void CFT_MakeYcc422ColAdjTbl(void *dst)
{
}

void CFT_MakeArgb8888ColAdjTbl(void *dstp)
{
    CftColTbl *dst = dstp;
    *dst = cftcoladjtbl;
}

/* The lower half of an ARGB8888 picture becomes the alpha of the upper half: dst is the alpha byte of a pixel above, src the
 * blue one of the pixel below, a grey picture there. 0 to 255 become 1 to 128, which is opaque on the PS2. */
void cft_MergeArgb8888mbAlpha(CftPlane *plane)
{
    int cols = plane->width / 16;
    int mbs = plane->height / 32;
    unsigned char *column = plane->base;
    unsigned char *dst, *src;
    int col, mb, row, pixel;

    for (col = 0; col < cols; col++) {
        dst = column + 3;
        src = dst + mbs * MB_ARGB8888_SIZE - 1;
        for (mb = 0; mb < mbs; mb++) {
            for (row = 0; row < 16; row++) {
                for (pixel = 0; pixel < 16; pixel++) {
                    *dst = (*src >> 1) + 1;
                    src += 4;
                    dst += 4;
                }
            }
        }
        column += mbs * 2 * MB_ARGB8888_SIZE;
    }
}

/* The lower half of a picture in YCC 4:2:0 macroblocks (384 bytes, the luminance first) goes through a table into the alpha of an
 * ARGB8888 picture. */
void cft_CopyMbAlphaToArgb8888(CftPlane *plane, CftArgbBuf *dest, unsigned char *table)
{
    int columns = plane->width / 16;
    int mbs = plane->height / 32;
    /* matching construct: src is set here too (natural: 64 words differ) */
    unsigned char *src = plane->base + mbs * MB_YCC420_SIZE;
    int stride = dest->stride;
    unsigned char *dst;
    int column, mb, row, pixel;

    for (column = 0; column < columns; column++) {
        src = plane->base + mbs * column * 2 * MB_YCC420_SIZE + mbs * MB_YCC420_SIZE;
        for (mb = 0; mb < mbs; mb++) {
            /* the macroblock's first alpha byte; a row of 16 pixels has 64 bytes */
            dst = dest->base + column * 64 + mb * stride * 16 + 3;
            for (row = 0; row < 16; row++) {
                for (pixel = 0; pixel < 16; pixel++) {
                    *dst = table[*src];
                    src++;
                    dst += 4;
                }
                dst += stride - 64;
            }
            src += 128; /* the two chrominances */
        }
    }
}

/* The same into a picture of ARGB8888 macroblocks. A macroblock has 256 luminances in 384 bytes there and 256 pixels of 4 bytes,
 * the alpha last, in 1024 here, both in the same order. A column of the source is twice as high as mbs, the picture above its
 * alpha. */
void cft_CopyMbAlphaToArgb8888mb(CftPlane *plane, CftArgbBuf *dest, unsigned char *table)
{
    int columns = plane->width / 16;
    int mbs = plane->height / 32;
    /* matching construct: as above (natural: 54 words differ) */
    unsigned char *src = plane->base + mbs * MB_YCC420_SIZE;
    unsigned char *dst = dest->base + 3;
    int column, mb, pixel;

    for (column = 0; column < columns; column++) {
        src = plane->base + mbs * column * 2 * MB_YCC420_SIZE + mbs * MB_YCC420_SIZE;
        dst = dest->base + mbs * column * MB_ARGB8888_SIZE + 3;
        for (mb = 0; mb < mbs; mb++) {
            for (pixel = 0; pixel < 256; pixel++) {
                *dst = table[*src];
                src++;
                dst += 4;
            }
            src += 128; /* the two chrominances */
        }
    }
}
