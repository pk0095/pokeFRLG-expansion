CeladonCity_DepartmentStore_5F_Frlg_MapScripts::
	.byte 0

CeladonCity_DepartmentStore_5F_EventScript_Gentleman::
    lock
    faceplayer
    goto_if_set FLAG_RECEIVED_MEGA_RING, CeladonCity_DepartmentStore_5F_EventScript_AlreadyGotMegaRing
    msgbox CeladonCity_DepartmentStore_5F_Text_MegaRingGift
    giveitem ITEM_MEGA_RING
    goto_if_eq VAR_RESULT, FALSE, EventScript_BagIsFull
    setflag FLAG_RECEIVED_MEGA_RING
    msgbox CeladonCity_DepartmentStore_5F_Text_MegaRingReceived
    release
    end

CeladonCity_DepartmentStore_5F_EventScript_AlreadyGotMegaRing::
    msgbox CeladonCity_DepartmentStore_5F_Text_AlreadyGotMegaRing
    release
    end

CeladonCity_DepartmentStore_5F_EventScript_Sailor::
	msgbox CeladonCity_DepartmentStore_5F_Text_HereForStatEnhancers, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_5F_EventScript_FloorSign::
	msgbox CeladonCity_DepartmentStore_5F_Text_Drugstore, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_5F_EventScript_ClerkXItems::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart CeladonCity_DepartmentStore_5F_XItems
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
CeladonCity_DepartmentStore_5F_XItems::
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_DEFEND
	.2byte ITEM_X_SPEED
	.2byte ITEM_X_SPECIAL
	.2byte ITEM_X_ACCURACY
	.2byte ITEM_GUARD_SPEC
	.2byte ITEM_DIRE_HIT
	.2byte ITEM_NONE
	release
	end


CeladonCity_DepartmentStore_5F_EventScript_ClerkMegaStones::
        lock
        faceplayer
        message gText_HowMayIServeYou
        waitmessage
        pokemart CeladonCity_DepartmentStore_5F_MegaStones
        msgbox gText_PleaseComeAgain
        release
        end

        .align 2
CeladonCity_DepartmentStore_5F_MegaStones::
        .2byte ITEM_VENUSAURITE
        .2byte ITEM_CHARIZARDITE_X
        .2byte ITEM_CHARIZARDITE_Y
        .2byte ITEM_BLASTOISINITE
        .2byte ITEM_BEEDRILLITE
        .2byte ITEM_PIDGEOTITE
        .2byte ITEM_RAICHUNITE_X
        .2byte ITEM_RAICHUNITE_Y
        .2byte ITEM_CLEFABLITE
        .2byte ITEM_ALAKAZITE
        .2byte ITEM_VICTREEBELITE
        .2byte ITEM_SLOWBRONITE
        .2byte ITEM_GENGARITE
        .2byte ITEM_STEELIXITE
        .2byte ITEM_KANGASKHANITE
        .2byte ITEM_STARMINITE
        .2byte ITEM_SCIZORITE
        .2byte ITEM_PINSIRITE
        .2byte ITEM_GYARADOSITE
        .2byte ITEM_AERODACTYLITE
        .2byte ITEM_DRAGONINITE
        .2byte ITEM_MEWTWONITE_X
        .2byte ITEM_MEWTWONITE_Y
        .2byte ITEM_HERACRONITE
        .2byte ITEM_SKARMORITE
        .2byte ITEM_TYRANITARITE
        .2byte ITEM_CHIMECHITE
        .2byte ITEM_LUCARIONITE
        .2byte ITEM_LUCARIONITE_Z
        .2byte ITEM_NONE


CeladonCity_DepartmentStore_5F_Text_HereForStatEnhancers::
    .string "I'm here for POKéMON stat\n"
    .string "enhancers.\p"
    .string "PROTEIN increases the base ATTACK\n"
    .string "power.\p"
    .string "IRON increases the base DEFENSE\n"
    .string "stat.$"

CeladonCity_DepartmentStore_5F_Text_Drugstore::
    .string "5F: DRUGSTORE$"

CeladonCity_DepartmentStore_5F_Text_MegaRingGift::
    .string "You look like a skilled POKéMON\n"
    .string "TRAINER.\p"
    .string "Allow me to give you something\n"
    .string "that may help on your journey.$"

CeladonCity_DepartmentStore_5F_Text_MegaRingReceived::
    .string "It's a MEGA RING!\p"
    .string "With this, certain POKéMON can\n"
    .string "MEGA EVOLVE during battle!$"

CeladonCity_DepartmentStore_5F_Text_AlreadyGotMegaRing::
    .string "Make good use of that MEGA RING.$"
