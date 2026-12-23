-- first.lua
-- Runs when the stage begins: starts its sounds, forbids healing and the Gate Disk on the players' panel, and resets
-- the variables that remember who stands in the quicksand and who has fallen. Then the picture lights up, the players
-- walk in and the layers of the display are shown.

-- Text for the speaker's name in a talk. Whose name it is cannot be seen here.
mswkNPC028 = "TALKFONT03/font00/I<0>"
funcPlayerStatusSet()
-- Plays together with the music QS_THEME, which is started further down.
be:sd("SOUND", nil, -1, "PLAY", "AM_DUNGE")
be:sd("NDMWPANEL", nil, -1, "NOHEALING", "I<1>")
be:sd("NDMWPANEL", nil, -1, "NOGATEDISK", "I<1>")
-- Which of the players 0 to 3 stands in the small (S), middle (M) or large (L) area of the quicksand; 0 is no.
g_matRideS0 = 0
g_matRideS1 = 0
g_matRideS2 = 0
g_matRideS3 = 0
g_matRideM0 = 0
g_matRideM1 = 0
g_matRideM2 = 0
g_matRideM3 = 0
g_matRideL0 = 0
g_matRideL1 = 0
g_matRideL2 = 0
g_matRideL3 = 0
-- Which of the players 0 to 3 has fallen; 0 is no.
g_fall0 = 0
g_fall1 = 0
g_fall2 = 0
g_fall3 = 0
-- Four places, each with a direction, for putting players back into the stage after a fall.
g_posTbl61 = {"V<-335,35,-245>/V<0,0,0>", "V<-335,35,-235>/V<0,0,0>", "V<-345,35,-245>/V<0,0,0>", "V<-345,35,-235>/V<0,0,0>"}
be:sd("SOUND", nil, -1, "PLAY", "QS_THEME")
-- The dark picture grows light while the players walk in; after a second they stand.
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
-- Shows every part of the stage's picture; ALLON takes no value.
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
