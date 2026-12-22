; Adds four directional lights to colours that a program has summed up where the packet will be built, and writes the
; colours: the end of the LIGHT_*_N_INFINITE_4 programs.
;
; In:   `light` at the directional lights' block: the x, y and z of the four directions, the ambient light with MC_AMBIENT,
;       four colours; `readSum` for the sums; the options of the including program.

#define readColour      VI06
#define directionsX     VF01
#define directionsY     VF02
#define directionsZ     VF03
#define colour0         VF04
#define colour1         VF05
#define colour2         VF06
#define colour3         VF07
#define cosines         VF08
#define lit4            VF09
#define normal4         VF12
#define before4         VF10
#define sum4            VF11
#define capped4         VF13
#define vertexColour4   VF14
#define ambientLight4   VF15
#define light4          VF19
#define writeColour     VI09

    ; The rows of directions, the colours, the first normals.
    ADDx.w colour0, VF00, VF00x             ILW.y readNormal, BATCH_ARRAYS(batch)
    ADDx.w colour1, VF00, VF00x             ILW.x readSum, LAYOUT_OUTPUT(VI00)
    ADDx.w colour2, VF00, VF00x             ILW.x left, BATCH_COUNTS(batch)
    ADDx.w colour3, VF00, VF00x             IADDIU readColour, light, 3
    ADDx.w ambientLight4, VF00, VF00x       LQI.xyzw normal4, (readNormal++)
    ADDx.w light4, VF00, VF00x              ILW.z writeColour, BATCH_ARRAYS(batch)
    NOP                                     LQ.xyzw directionsX, 0(light)
    NOP                                     LQ.xyzw directionsY, 1(light)
    NOP                                     LQ.xyzw directionsZ, 2(light)
    NOP                                     IADD readSum, readSum, batch
#if !MC_AMBIENT && !MC_DIFFUSE
    MULAx.xyzw ACC, directionsX, normal4    LQ.xyz colour0, 0(readColour)
    MADDAy.xyzw ACC, directionsY, normal4   LQ.xyz colour1, 1(readColour)
    MADDz.xyzw cosines, directionsZ, normal4 LQI.xyzw normal4, (readNormal++)
    NOP                                     LQ.xyz colour2, 2(readColour)
    NOP                                     LQ.xyz colour3, 3(readColour)
    NOP                                     LOI 255.0
    MAXx.xyzw lit4, cosines, VF00x          NOP
    MULAx.xyzw ACC, directionsX, normal4    LQI.xyzw before4, (readSum++)
    MADDAy.xyzw ACC, directionsY, normal4   NOP
#elif !MC_DIFFUSE
    MULAx.xyzw ACC, directionsX, normal4    LQ.xyz ambientLight4, 0(readColour)
    MADDAy.xyzw ACC, directionsY, normal4   LQ.xyz colour0, 1(readColour)
    MADDz.xyzw cosines, directionsZ, normal4 LQI.xyzw normal4, (readNormal++)
    NOP                                     LQ.xyz colour1, 2(readColour)
    NOP                                     LQ.xyz colour2, 3(readColour)
    NOP                                     LQ.xyz colour3, 4(readColour)
    NOP                                     LOI 255.0
    MAXx.xyzw lit4, cosines, VF00x          LQ.xyzw vertexColour4, 0(writeColour)
    MULAx.xyzw ACC, directionsX, normal4    LQI.xyzw before4, (readSum++)
    MADDAy.xyzw ACC, directionsY, normal4   NOP
#elif !MC_AMBIENT
    MULAx.xyzw ACC, directionsX, normal4    LQ.xyz colour0, 0(readColour)
    MADDAy.xyzw ACC, directionsY, normal4   LQ.xyz colour1, 1(readColour)
    MADDz.xyzw cosines, directionsZ, normal4 LQI.xyzw normal4, (readNormal++)
    NOP                                     LQ.xyz colour2, 2(readColour)
    NOP                                     LQ.xyz colour3, 3(readColour)
    MUL.w sum4, colour0, VF00               LOI 255.0
    MAXx.xyzw lit4, cosines, VF00x          LQ.xyzw vertexColour4, 0(writeColour)
    MULAx.xyzw ACC, directionsX, normal4    LQI.xyzw before4, (readSum++)
    MADDAy.xyzw ACC, directionsY, normal4   NOP
#else
    MULAx.xyzw ACC, directionsX, normal4    LQ.xyz colour0, 1(readColour)
    MADDAy.xyzw ACC, directionsY, normal4   LQ.xyz colour1, 2(readColour)
    MADDz.xyzw cosines, directionsZ, normal4 LQI.xyzw normal4, (readNormal++)
    NOP                                     LQ.xyz colour2, 3(readColour)
    NOP                                     LQ.xyz colour3, 4(readColour)
    NOP                                     LQ.xyz ambientLight4, 0(readColour)
    MAXx.xyzw lit4, cosines, VF00x          LQ.xyzw vertexColour4, 0(writeColour)
    MULAx.xyzw ACC, directionsX, normal4    LQI.xyzw before4, (readSum++)
    MADDAy.xyzw ACC, directionsY, normal4   LOI 255.0
#endif
    MADDz.xyzw cosines, directionsZ, normal4 NOP
    MULAx.xyzw ACC, colour0, lit4           NOP
    MADDAy.xyzw ACC, colour1, lit4          NOP
#if !MC_DIFFUSE
    MADDAz.xyzw ACC, colour2, lit4          LQI.xyzw normal4, (readNormal++)
    MADDAw.xyzw ACC, colour3, lit4          NOP
#else
    MADDAz.xyzw ACC, colour2, lit4          NOP
    MADDw.xyzw light4, colour3, lit4        LQI.xyzw normal4, (readNormal++)
    MULA.xyzw ACC, light4, vertexColour4    NOP
#endif
#if MC_AMBIENT
    MADDA.xyzw ACC, ambientLight4, vertexColour4 NOP
#endif
    MADDw.xyzw sum4, before4, VF00w         NOP

    ; Add the four directional lights to each sum and store the colour. The colours have 1 in w, so the four cosines
    ; count into the alpha.
directionalVertex:
    MAXx.xyzw lit4, cosines, VF00x          ISUBIU left, left, 1
#if !MC_DIFFUSE
    MULAx.xyzw ACC, directionsX, normal4    LQI.xyzw before4, (readSum++)
    MADDAy.xyzw ACC, directionsY, normal4   NOP
    MADDz.xyzw cosines, directionsZ, normal4 NOP
    MINIi.xyzw capped4, sum4, I             LQI.xyzw normal4, (readNormal++)
#endif
#if !MC_AMBIENT && !MC_DIFFUSE
    MULAx.xyzw ACC, colour0, lit4           NOP
#else
    MULAx.xyzw ACC, colour0, lit4           LQ.xyzw vertexColour4, 1(writeColour)
#endif
    MADDAy.xyzw ACC, colour1, lit4          NOP
    MADDAz.xyzw ACC, colour2, lit4          NOP
#if !MC_AMBIENT && !MC_DIFFUSE
    MADDAw.xyzw ACC, colour3, lit4          IBGTZ left, directionalVertex
#elif !MC_DIFFUSE
    MADDAw.xyzw ACC, colour3, lit4          NOP
    MADDA.xyzw ACC, ambientLight4, vertexColour4 IBGTZ left, directionalVertex
#elif !MC_AMBIENT
    MADDw.xyzw light4, colour3, lit4        NOP
    MINIi.xyzw capped4, sum4, I             NOP
    MULAx.xyzw ACC, directionsX, normal4    LQI.xyzw before4, (readSum++)
    MADDAy.xyzw ACC, directionsY, normal4   NOP
    MADDz.xyzw cosines, directionsZ, normal4 LQI.xyzw normal4, (readNormal++)
    MULA.xyzw ACC, light4, vertexColour4    IBGTZ left, directionalVertex
#else
    MADDw.xyzw light4, colour3, lit4        NOP
    MINIi.xyzw capped4, sum4, I             NOP
    MULAx.xyzw ACC, directionsX, normal4    LQI.xyzw before4, (readSum++)
    MADDAy.xyzw ACC, directionsY, normal4   NOP
    MADDz.xyzw cosines, directionsZ, normal4 LQI.xyzw normal4, (readNormal++)
    MULA.xyzw ACC, light4, vertexColour4    NOP
    MADDA.xyzw ACC, ambientLight4, vertexColour4 IBGTZ left, directionalVertex
#endif
    MADDw.xyzw sum4, before4, VF00w         SQI.xyzw capped4, (writeColour++)
    NOP                                     JR next
    NOP                                     IADDIU chain, chain, 1
