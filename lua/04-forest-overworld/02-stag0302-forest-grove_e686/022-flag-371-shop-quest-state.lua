-- gene151.lua
-- Victory in the timed fight at the Stone Circle: runs when enemy group 151 is finished, if a player is alive and
-- time is not up. The eight Gekomon celebrate and leave, box group 2 appears as the reward and the circle gate opens.
-- Flags 371 (shop quest state), 372 and 373 record the first, second and third victory; no other script of this stage
-- asks for them.
mswk60002 = "TALKFONT01/font00/I<14>"
local local_0
-- The HP of all players together; 0 means the whole party is down, and then there is no victory.
local total = 0
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        total = total + be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
    end
end
-- g_IFLG00 is 1 when time ran out first (tim_g_orbz03.lua). A count of 0 or less means that no scene is playing.
if g_IFLG00 ~= 1 and total ~= 0 and be:DMgetCount() <= 0 then
    -- -1: no scene, but a shop or status window is open. It is closed first.
    if be:DMgetCount() == -1 then
        be:sd("SUBWND", nil, -1, "REMOVE")
        be:DMchkSD("SUBWND", nil, -1, "ISRUN", "!=0")
    end
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR", 10)
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR", 10)
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    -- One flag more with each victory: 371, then 372, then 373. After the third nothing more is recorded.
    if be:FLGisOn(371) == 0 then
        be:FLGset(371, 1)
    elseif be:FLGisOn(372) == 0 and be:FLGisOn(371) == 1 then
        be:FLGset(372, 1)
    elseif be:FLGisOn(373) == 0 and be:FLGisOn(372) == 1 and be:FLGisOn(371) == 1 then
        be:FLGset(373, 1)
    end
    -- The eight Gekomon stop summoning and stand; the scene waits until they do.
    be:DMsetSD("MODELCTRL", "n_gekoa", 1, "SQ_WAIT02", 15)
    be:DMsetSD("MODELCTRL", "n_gekoa", 2, "SQ_WAIT02", 15)
    be:DMsetSD("MODELCTRL", "n_gekoa", 3, "SQ_WAIT02", 15)
    be:DMsetSD("MODELCTRL", "n_gekoa", 4, "SQ_WAIT02", 15)
    be:DMsetSD("MODELCTRL", "n_gekoa", 5, "SQ_WAIT02", 15)
    be:DMsetSD("MODELCTRL", "n_gekoa", 6, "SQ_WAIT02", 15)
    be:DMsetSD("MODELCTRL", "n_gekoa", 7, "SQ_WAIT02", 15)
    be:DMsetSD("MODELCTRL", "n_gekoa", 8, "SQ_WAIT02", 15)
    be:DMchkSD("MODELCTRL", "n_gekoa", 8, "ISSEQNAME", "SQ_WAIT02", "==0")
    -- The two orbs, the timer of the fight, play their victory sequence.
    be:DMsetSD("MODELCTRL", "g_orb2z03", 0, "SQ_WIN", 45)
    be:DMsetSD("MODELCTRL", "g_orbz03", 0, "SQ_WIN", 45)
    -- The Gekomon's sequence for a won fight; after a lost one they play SQ_RAZZ instead.
    be:DMsetSD("MODELCTRL", "n_gekoa", 1, "SQ_CRED", 35)
    be:DMsetSD("MODELCTRL", "n_gekoa", 2, "SQ_CRED", 35)
    be:DMsetSD("MODELCTRL", "n_gekoa", 3, "SQ_CRED", 35)
    be:DMsetSD("MODELCTRL", "n_gekoa", 4, "SQ_CRED", 35)
    be:DMsetSD("MODELCTRL", "n_gekoa", 5, "SQ_CRED", 35)
    be:DMsetSD("MODELCTRL", "n_gekoa", 6, "SQ_CRED", 35)
    be:DMsetSD("MODELCTRL", "n_gekoa", 7, "SQ_CRED", 35)
    be:DMsetSD("MODELCTRL", "n_gekoa", 8, "SQ_CRED", 35)
    be:DMchkSD("MODELCTRL", "n_gekoa", 8, "ISSEQNAME", "SQ_CRED", "==0")
    -- The message that the quest is completed, then the victory sound.
    funcOpenMessage("mess")
    funcOneMessage(mswk60002)
    funcCloseMessage("mess", "demo")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET")
    be:DMsetSD("SOUND", nil, -1, "PLAY", "BT_WIN03", 5)
    -- After four and a half seconds they stand again, then leave, half of them a little later than the others.
    be:DMsetSD("MODELCTRL", "n_gekoa", 1, "SQ_WAIT02", 270)
    be:DMsetSD("MODELCTRL", "n_gekoa", 2, "SQ_WAIT02", 270)
    be:DMsetSD("MODELCTRL", "n_gekoa", 3, "SQ_WAIT02", 270)
    be:DMsetSD("MODELCTRL", "n_gekoa", 4, "SQ_WAIT02", 270)
    be:DMsetSD("MODELCTRL", "n_gekoa", 5, "SQ_WAIT02", 270)
    be:DMsetSD("MODELCTRL", "n_gekoa", 6, "SQ_WAIT02", 270)
    be:DMsetSD("MODELCTRL", "n_gekoa", 7, "SQ_WAIT02", 270)
    be:DMsetSD("MODELCTRL", "n_gekoa", 8, "SQ_WAIT02", 270)
    be:DMchkSD("MODELCTRL", "n_gekoa", 8, "ISSEQNAME", "SQ_WAIT02", "==0")
    be:DMsetSD("MODELCTRL", "n_gekoa", 1, "SQ_EXIT", 5)
    be:DMsetSD("MODELCTRL", "n_gekoa", 2, "SQ_EXIT", 75)
    be:DMsetSD("MODELCTRL", "n_gekoa", 3, "SQ_EXIT", 5)
    be:DMsetSD("MODELCTRL", "n_gekoa", 4, "SQ_EXIT", 75)
    be:DMsetSD("MODELCTRL", "n_gekoa", 5, "SQ_EXIT", 5)
    be:DMsetSD("MODELCTRL", "n_gekoa", 6, "SQ_EXIT", 75)
    be:DMsetSD("MODELCTRL", "n_gekoa", 7, "SQ_EXIT", 5)
    be:DMsetSD("MODELCTRL", "n_gekoa", 8, "SQ_EXIT", 75)
    be:DMchkSD("MODELCTRL", "n_gekoa", 8, "ISSEQNAME", "SQ_EXIT", "==0")
    -- The reward box (group GBOX-02) appears. What is in it is in the stage's generator files, one for each
    -- difficulty.
    be:DMsetSD("GENERATER", nil, -1, "START", "GBOX-02", 80)
    -- Two sounds that are also played after a failure; what they are is not known from the scripts.
    be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_VENOM", 85)
    be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_FORR1", 85)
    -- The timer orbs go off, the circle gate opens and its invisible wall is lifted, so the party can leave.
    be:DMsetSD("MODELCTRL", "g_orb2z03", 0, "SQ_POWEROF", 85)
    be:DMsetSD("MODELCTRL", "g_orbz03", 0, "SQ_POWEROF", 85)
    be:DMsetSD("MODELCTRL", "g_circlegatez03", 0, "SQ_SWON", 90)
    be:DMsetSD("HITLANDMODEL", "hitcirclegatez03", 0, "OFFHIT", 90)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 90)
    -- Everybody may move again.
    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 105)
    be:DMrun()
else
end
