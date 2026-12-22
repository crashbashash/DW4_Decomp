-- gl2_f_luce.lua
-- Called by a sequence of Lucemon: if his missile objects (x_035factn06a) 0, 1 and 2 are all still there he goes back
-- to waiting, otherwise he plays his missile sequence. Object 0 is checked twice.
if be:MDLisLive("x_035factn06a", 0) == 1 and be:MDLisLive("x_035factn06a", 1) == 1 and be:MDLisLive("x_035factn06a", 2) == 1 and be:MDLisLive("x_035factn06a", 0) == 1 then
    be:sd("MODELCTRL", "f_luce", 0, "SQ_WAIT", 0)
else
    be:sd("MODELCTRL", "f_luce", 0, "SQ_MISSILE", 0)
end
