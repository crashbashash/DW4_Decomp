-- matg00.lua
-- When a player first enters the area, a short camera scene shows the factory gate on the river, and the gate is
-- switched on a second after the scene is started. Models are held still until the scene ends. What the gate does
-- once switched on is not shown here.

-- g_IFLG09: the gate scene has been started in this visit, so it does not come twice.
if be:MATisPlayer() == 1 and g_IFLG09 ~= 1 and be:DMgetCount() == 0 then
    g_IFLG09 = 1
    -- g_IFLG10 belongs to the boat's break script brk_r_boatz01, which destroys the gate and its eyes. That it is
    -- reset here for that script is likely, not certain.
    g_IFLG10 = 0
    -- All models stand still while the camera is away.
    be:sd("MODELCTRL", nil, -1, "OFCTRL")
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "gate", 30)
    -- Waits until the scene's camera has begun; the wait below lasts until it has finished.
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
    -- WN01 holds players' displays; it is hidden during the scene and shown again at its end.
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
    be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA", 0)
    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 0)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET")
    be:DMrun()
    -- Sent outside the scene: the gate is switched on 60 frames (one second) from now, whether or not the camera has
    -- finished.
    be:sd("MODELCTRL", "g_factgatez06", 0, "SQ_SWON", 60)
end
