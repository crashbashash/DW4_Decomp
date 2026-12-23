-- start.lua
-- Prepares Apocalymon's room when the stage's files are loaded, before first.lua plays the entry scene. Sets the
-- lights, puts the players in a waiting pose and places the platform parts, the five stone balls (g_b01cpole) around
-- Apocalymon and two rings of five g_b01dmgf objects, all behind a dark screen.
funcStartLayerSet()
-- Only when the light setting of the options is not 0: one light of the room gets grey, the other a faint violet.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<0.8,0.8,0.8>/V<0.8,0.8,0.8>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.2,0.1,0.2>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
-- The waiting pose is sent now and once more a frame later. Why twice is not known.
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT", 1)
-- Twelve platform parts: four at the outer corners, eight in a ring higher up. Every second one comes 20 frames
-- later; the reason is not known.
be:sd("MODELCTRL", "g_b01base1", 0, "GENERATE", "V<630,-760,-630>/V<0,0,0>")
be:sd("MODELCTRL", "g_b01base1", 1, "GENERATE", "V<-630,-760,-630>/V<0,0,0>", 20)
be:sd("MODELCTRL", "g_b01base1", 2, "GENERATE", "V<630,-760,630>/V<0,0,0>")
be:sd("MODELCTRL", "g_b01base1", 3, "GENERATE", "V<-630,-760,630>/V<0,0,0>", 20)
be:sd("MODELCTRL", "g_b01base1", 4, "GENERATE", "V<-235,-460,-565>/V<0,0,0>")
be:sd("MODELCTRL", "g_b01base1", 5, "GENERATE", "V<-565,-460,-235>/V<0,0,0>", 20)
be:sd("MODELCTRL", "g_b01base1", 6, "GENERATE", "V<-565,-460,235>/V<0,0,0>")
be:sd("MODELCTRL", "g_b01base1", 7, "GENERATE", "V<-235,-460,565>/V<0,0,0>", 20)
be:sd("MODELCTRL", "g_b01base1", 8, "GENERATE", "V<235,-460,565>/V<0,0,0>")
be:sd("MODELCTRL", "g_b01base1", 9, "GENERATE", "V<565,-460,235>/V<0,0,0>", 20)
be:sd("MODELCTRL", "g_b01base1", 10, "GENERATE", "V<565,-460,-235>/V<0,0,0>")
be:sd("MODELCTRL", "g_b01base1", 11, "GENERATE", "V<235,-460,-565>/V<0,0,0>", 20)
-- A single base part in the middle of the room.
be:sd("MODELCTRL", "g_b01base2", 0, "GENERATE", "V<0,0,0>/V<0,0,0>")
-- The five stone balls the players can break. When the last one is gone, Apocalymon's second half of the fight
-- begins.
be:sd("MODELCTRL", "g_b01cpole", 0, "GENERATE", "V<-46.25,20,33.75>/V<0,0,0>")
be:sd("MODELCTRL", "g_b01cpole", 1, "GENERATE", "V<-46.25,20,-33.75>/V<0,0,0>")
be:sd("MODELCTRL", "g_b01cpole", 2, "GENERATE", "V<17.5,20,-53.75>/V<0,0,0>")
be:sd("MODELCTRL", "g_b01cpole", 3, "GENERATE", "V<56.25,20,0>/V<0,0,0>")
be:sd("MODELCTRL", "g_b01cpole", 4, "GENERATE", "V<17.5,20,53.75>/V<0,0,0>")
-- Inner ring: five objects, each turned 72 degrees further. What they do is not shown in this script.
be:sd("MODELCTRL", "g_b01dmgf1", 0, "GENERATE", "V<-25,30.625,0>/V<0,0,0>")
be:sd("MODELCTRL", "g_b01dmgf1", 1, "GENERATE", "V<-7.725,30.625,23.776>/V<0,72,0>")
be:sd("MODELCTRL", "g_b01dmgf1", 2, "GENERATE", "V<20.225,30.625,14.694>/V<0,144,0>")
be:sd("MODELCTRL", "g_b01dmgf1", 3, "GENERATE", "V<20.225,30.625,-14.694>/V<0,216,0>")
be:sd("MODELCTRL", "g_b01dmgf1", 4, "GENERATE", "V<-7.725,30.625,-23.776>/V<0,-72,0>")
-- Outer ring of five, lower and further from the middle, turned in the same way.
be:sd("MODELCTRL", "g_b01dmgf2", 0, "GENERATE", "V<-93.125,11.25,0>/V<0,0,0>")
be:sd("MODELCTRL", "g_b01dmgf2", 1, "GENERATE", "V<-28.75,11.25,88.75>/V<0,72,0>")
be:sd("MODELCTRL", "g_b01dmgf2", 2, "GENERATE", "V<75.625,11.25,55>/V<0,144,0>")
be:sd("MODELCTRL", "g_b01dmgf2", 3, "GENERATE", "V<75.625,11.25,-55>/V<0,216,0>")
be:sd("MODELCTRL", "g_b01dmgf2", 4, "GENERATE", "V<-28.75,11.25,-88.75>/V<0,288,0>")
-- The model that covers the picture: dark at once, so that nobody sees the room being set up.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
