-- keychain.lua
-- Prince Mamemon takes nine Key Chains from player 1 and gives the next of twelve fixed rewards, weapons or armor, if
-- there is room in the Device Folder. Runs when the talking player accepts the trade in bML01055.lua. Flags 392 to
-- 403 are set one by one, so each reward comes only once and in order.
mswk25000 = "TALKFONT02/font00/I<30>"
mswk25001 = "TALKFONT02/font00/I<31>"
mswk25002 = "TALKFONT01/font00/I<32>"
mswk25003 = "TALKFONT01/font00/I<33>"
mswk25004 = "TALKFONT01/font00/I<34>"
mswk25005 = "TALKFONT01/font00/I<35>"
mswk25006 = "TALKFONT01/font00/I<36>"
mswk25007 = "TALKFONT01/font00/I<37>"
mswk25008 = "TALKFONT01/font00/I<38>"
mswk25009 = "TALKFONT01/font00/I<39>"
mswk25010 = "TALKFONT01/font00/I<40>"
mswk25011 = "TALKFONT01/font00/I<41>"
mswk25012 = "TALKFONT01/font00/I<42>"
mswk25013 = "TALKFONT01/font00/I<43>"
mswk25014 = "TALKFONT02/font00/I<44>"
mswk25015 = "TALKFONT02/font00/I<45>"
mswk25016 = "TALKFONT02/font00/I<46>"
-- Flags 392 to 403: reward 1 to 12 given. Each block below handles the first reward not given yet; they differ in
-- flag, reward and text, and reward 5 also sets g_lFLG16.
if be:FLGisOn(392) == 0 then
    -- Closes the talk window still open from the choice in bML01055.lua. What 'noturn' changes is not shown here.
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    -- Is there room in player 1's Device Folder? Player 1 is always the one asked, whoever is talking.
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(392, 1)
        -- Takes nine of disk item 11, the Key Chain, from player 1. The number he has is not checked here.
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Reward 1, Beam Magnum alpha. The values are table, row, revision, sockets: row 200 of the weapon table,
        -- revision 10, 1 socket.
        be:SYSctlDeviceFolder("SET", 0, "weapon", 200, 10, 1)
        -- He is delighted and promises a gift; then a message without a speaker names the item received, with a
        -- jingle.
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25002)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        -- He says that he has more items to trade. The same line follows every reward, even the last.
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        -- Starts the lobby's sounds again and shows the players' displays, which were hidden for the talk.
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    -- Folder full: he says so and asks the player to come back with free space. Nothing is taken and no flag is set.
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(392) == 1 and be:FLGisOn(393) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(393, 1)
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Reward 2: Cipher Core beta, armor.
        be:SYSctlDeviceFolder("SET", 0, "armor1", 10, 20, 1)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25003)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(393) == 1 and be:FLGisOn(394) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(394, 1)
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Reward 3: Van Blade delta, a weapon.
        be:SYSctlDeviceFolder("SET", 0, "weapon", 8, 30, 2)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25004)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(394) == 1 and be:FLGisOn(395) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(395, 1)
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Reward 4: Rune Blade gamma, a weapon.
        be:SYSctlDeviceFolder("SET", 0, "weapon", 62, 40, 2)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25005)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(395) == 1 and be:FLGisOn(396) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        -- From this flag on, start.lua and n_prmame_00.lua ask for the reward flags too: whether he stands here and
        -- what he says.
        be:FLGset(396, 1)
        -- A global that lasts only for this visit, set with reward 5 alone. What it is for is not known.
        g_lFLG16 = 1
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Reward 5: Element Core gamma, armor.
        be:SYSctlDeviceFolder("SET", 0, "armor1", 20, 50, 2)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25006)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(396) == 1 and be:FLGisOn(397) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(397, 1)
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Reward 6: Yasha Glass beta, a weapon.
        be:SYSctlDeviceFolder("SET", 0, "weapon", 91, 60, 2)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25007)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(397) == 1 and be:FLGisOn(398) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(398, 1)
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Reward 7: Fang Smasher alpha, a weapon (row 115 of the weapon table). The message calls it Blood Horn
        -- alpha, a slip of the original.
        be:SYSctlDeviceFolder("SET", 0, "weapon", 115, 75, 2)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25008)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(398) == 1 and be:FLGisOn(399) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(399, 1)
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Reward 8: Aegis Core beta, armor.
        be:SYSctlDeviceFolder("SET", 0, "armor1", 4, 90, 3)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25009)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(399) == 1 and be:FLGisOn(400) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(400, 1)
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Reward 9: V EXP Board gamma, from the second armor table, without sockets.
        be:SYSctlDeviceFolder("SET", 0, "armor2", 32, 110, 0)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25010)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(400) == 1 and be:FLGisOn(401) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(401, 1)
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Reward 10: Onslaught epsilon, a weapon.
        be:SYSctlDeviceFolder("SET", 0, "weapon", 49, 150, 3)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25011)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
elseif be:FLGisOn(401) == 1 and be:FLGisOn(402) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(402, 1)
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Reward 11: Drill Bunker epsilon, a weapon.
        be:SYSctlDeviceFolder("SET", 0, "weapon", 199, 200, 4)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25012)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
-- The last reward. Once flag 403 is on, no block fits any more and the script does nothing.
elseif be:FLGisOn(402) == 1 and be:FLGisOn(403) == 0 then
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
    if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
        be:FLGset(403, 1)
        be:SYSctlDiskFolder("CLR", 0, 11, 9)
        -- Reward 12: Vulture Core gamma, armor.
        be:SYSctlDeviceFolder("SET", 0, "armor1", 8, 250, 4)
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25000)
        funcOneMessage(mswk25001)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("mess")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ITEM_GET", 30)
        funcOneMessage(mswk25013)
        funcCloseMessage("mess", "n_prmame", "プリンスマメモン", 0, "noturn")
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25014)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY")
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY")
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
        funcOpenMessage("talk", "n_prmame", "プリンスマメモン", 0)
        funcOneMessage(mswk25015)
        funcOneMessage(mswk25016)
        funcCloseMessage("talk", "n_prmame", "プリンスマメモン", 0)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMrun()
    end
end
