-- tim_g_orbz03.lua
-- Time is up in the fight at the Stone Circle: called by the timer orb's sequence SQ_SWON. If a player still has HP,
-- the quest is failed: the waves stop, the Geko, Otama and Tonogeko left die, a message tells of the failure, the
-- eight Gekomon leave and the circle gate opens. Flag 64, which starts the fight, is already off by then
-- (mate00.lua).
mswk60003 = "TALKFONT01/font00/I<29>"
local local_0
-- The HP of all players together; 0 means the whole party is down, which is the business of end_g_000bcaps.lua.
local total = 0
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        total = total + be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
    end
end
-- Only if no scene is playing and no shop or status window is open (that would be -1).
if be:DMgetCount() == 0 and total ~= 0 then
    -- The fight is lost: gene151.lua asks for this and then does not play the victory scene.
    g_IFLG00 = 1
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR", 10)
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR", 10)
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    -- No more enemies from the waves of the fight: 139, then 131, then one of s01 to s05.
    be:sd("GENERATER", nil, -1, "STOP", "GENE-s01")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-s02")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-s03")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-s04")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-s05")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-131")
    be:sd("GENERATER", nil, -1, "STOP", "GENE-139")
    -- The summoned enemies still alive play their death sequence.
    be:sd("ENEMY", "e_geko", -1, "SQ_DDMG", 15)
    be:sd("ENEMY", "e_otama", -1, "SQ_DDMG", 15)
    be:sd("ENEMY", "e_tonogeko", -1, "SQ_DDMG", 15)
    -- Closes the boss HP bar if Tonogekomon had already come.
    if be:MDLisLive("i_bosshp14", 0) == 1 then
        be:sd("MODELCTRL", "i_bosshp14", 0, "SQ_CLOSE")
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
    -- Their sequence for a lost fight; after a victory they play SQ_CRED instead. What the movement looks like is not
    -- known from the scripts.
    be:DMsetSD("MODELCTRL", "n_gekoa", 1, "SQ_RAZZ", 35)
    be:DMsetSD("MODELCTRL", "n_gekoa", 2, "SQ_RAZZ", 35)
    be:DMsetSD("MODELCTRL", "n_gekoa", 3, "SQ_RAZZ", 35)
    be:DMsetSD("MODELCTRL", "n_gekoa", 4, "SQ_RAZZ", 35)
    be:DMsetSD("MODELCTRL", "n_gekoa", 5, "SQ_RAZZ", 35)
    be:DMsetSD("MODELCTRL", "n_gekoa", 6, "SQ_RAZZ", 35)
    be:DMsetSD("MODELCTRL", "n_gekoa", 7, "SQ_RAZZ", 35)
    be:DMsetSD("MODELCTRL", "n_gekoa", 8, "SQ_RAZZ", 35)
    be:DMchkSD("MODELCTRL", "n_gekoa", 8, "ISSEQNAME", "SQ_RAZZ", "==0")
    -- The message: time is up and the quest is failed.
    funcOpenMessage("mess")
    funcOneMessage(mswk60003)
    funcCloseMessage("mess", "demo")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET")
    -- The sound for the failure; gene151.lua plays BT_WIN03 at the same point.
    be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DONOT", 5)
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
    -- Two sounds that are also played after a victory; what they are is not known from the scripts.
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
end
