-- first.lua
-- Runs when the stage begins: sets up the players' status, starts the dungeon sounds and quest music, forbids healing
-- techniques and the Gate Disk, resets the variables for the quicksand and for falls, then fades the picture in and
-- lets the players walk in.

-- Text for the speaker's name in a talk window.
mswkNPC028 = "TALKFONT03/font00/I<0>"
funcPlayerStatusSet()
be:sd("SOUND", nil, -1, "PLAY", "AM_DUNGE")
-- In this stage the players can use neither healing nor the Gate Disk.
be:sd("NDMWPANEL", nil, -1, "NOHEALING", "I<1>")
be:sd("NDMWPANEL", nil, -1, "NOGATEDISK", "I<1>")
-- Who stands in the small (S), middle (M) and large (L) area of the quicksand, one variable per player; matt07 to
-- matt09 note it.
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
-- Which of the four players has fallen.
g_fall0 = 0
g_fall1 = 0
g_fall2 = 0
g_fall3 = 0
-- Place and direction for each of the four players to be put back to after a fall.
g_posTbl61 = {"V<-335,35,-245>/V<0,0,0>", "V<-335,35,-235>/V<0,0,0>", "V<-345,35,-245>/V<0,0,0>", "V<-345,35,-235>/V<0,0,0>"}
be:sd("SOUND", nil, -1, "PLAY", "QS_THEME")
-- The picture becomes light, the players walk in and then stand.
be:sd("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 5)
be:sd("PLAYER", nil, -1, "SQ_DEMOWALK", 15)
be:sd("PLAYER", nil, -1, "SQ_WAIT", 60)
-- Shows every part of the models' switches, for all models.
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
