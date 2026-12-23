-- aim_e_mecha4bs.lua
-- Called by a sequence of an e_mecha4bs enemy that asks where to go: sets as its target the one of four places in the
-- arena over which the model f_devl1c last appeared. g_UFOPos holds the place, 0 to 3; when it is -1, none is chosen
-- and no target is set.
if g_UFOPos == 0 then
    be:MDLsetWorldPosTarget("V<40.0,10.0,-40.0>/V<0.0,0.0,0.0>")
elseif g_UFOPos == 1 then
    be:MDLsetWorldPosTarget("V<40.0,10.0,40.0>/V<0.0,0.0,0.0>")
elseif g_UFOPos == 2 then
    be:MDLsetWorldPosTarget("V<-40.0,10.0,40.0>/V<0.0,0.0,0.0>")
elseif g_UFOPos == 3 then
    be:MDLsetWorldPosTarget("V<-40.0,10.0,-40.0>/V<0.0,0.0,0.0>")
end
