#include "raylib.h"
#include <stdio.h>
#include <string.h>

#define DIARY_COUNT 4

int matchPosition = -1;


void computeLPS(char P[], int m, int lps[])
{
    int i = 1, len = 0;
    lps[0] = 0;
    while (i < m)
    {
        if (P[i] == P[len])
        {
            len++;
            lps[i] = len;
            i++;
        }
        else if (len > 0)
        {
            len = lps[len - 1];
        }
        else
        {
            lps[i] = 0;
            i++;
        }
    }
}



void KMP(char T[], char P[], int n, int m)
{
    int lps[m];
    computeLPS(P, m, lps);
    int i = 0, j = 0;
    while (i < n)
    {
        if (T[i] == P[j])
        {
            i++;
            j++;
            if (j == m)
            {
                matchPosition = i - m;
                printf("Found at %d\n", i - m);
                j = lps[j - 1];
            }
        }
        else if (j > 0)
        {
            j = lps[j - 1];
        }
        else
        {
            i++;
        }
    }
}



void DrawWrappedText(Font font, const char *text, int x, int y, float fontSize, float spacing, float maxWidth, Color color)
{
    char line[256] = "";
    char word[100];
    int wordIndex = 0;
    int drawY = y;
    for (int i = 0; ; i++)
    {
        char c = text[i];
        if (c == ' ' || c == '\0')
        {
            word[wordIndex] = '\0';
            char testLine[256];
            if (line[0] == '\0')
                strcpy(testLine, word);
            else
                snprintf(testLine, sizeof(testLine), "%s %s", line, word);
            if (MeasureTextEx(font, testLine, fontSize, spacing).x > maxWidth && line[0] != '\0')
            {
                DrawTextEx(font, line, (Vector2){(float)x, (float)drawY}, fontSize, spacing, color);
                drawY += (int)(fontSize + 10);
                strcpy(line, word);
            }
            else
                strcpy(line, testLine);
            wordIndex = 0;
            if (c == '\0')
                break;
        }
        else if (wordIndex < 98)
        {
            word[wordIndex++] = c;
        }
    }
    if (line[0] != '\0')
        DrawTextEx(font, line, (Vector2){(float)x, (float)drawY}, fontSize, spacing, color);
}



void DrawPrompt(Font font, const char *message)
{
    DrawRectangle(300, 520, 400, 45, Fade(BLACK, 0.9f));
    DrawRectangleLines(300, 520, 400, 45, GOLD);
    DrawTextEx(font, message, (Vector2){340, 530}, 23, 1, RAYWHITE);
}

void DrawPanel(Color color)
{
    DrawRectangle(0, 0, 1000, 600, Fade(BLACK, 0.85f));
    DrawRectangle(150, 65, 700, 470, color);
    DrawRectangleLinesEx( (Rectangle){150, 65, 700, 470}, 4, (Color){95, 60, 35, 255} );
}


int main()
{
    InitWindow(1000, 600, "Haunted Mansion");
    SetExitKey(KEY_NULL); // close panels
    SetTargetFPS(60);


    Texture2D room = LoadTexture("EntranceHall.png");
    Texture2D corridor = LoadTexture("Corridor.png");
    Texture2D library = LoadTexture("Library.png");
    Texture2D livingRoom = LoadTexture("LivingRoom.png");
    Texture2D bedroom = LoadTexture("Bedroom.png");
    Texture2D kitchen = LoadTexture("Kitchen.png");
    Texture2D archive = LoadTexture("Archive.png");
    Texture2D playerImage = LoadTexture("player.png");

    Font font = LoadFontEx("C:/Windows/Fonts/times.ttf", 32, 0, 250);

    bool customFont = IsFontValid(font);
    if (!customFont)
        font = GetFontDefault();
    Vector2 player = {480, 280};
    float speed = 200.0f;
    int playerSize = 30;
    Rectangle obstacles[] = {
        {75, 155, 140, 85},
        {795, 160, 145, 85},
        {350, 20, 48, 145},
        {610, 20, 48, 145},
        {325, 430, 45, 85},
        {605, 430, 45, 85},
        {405, 430, 190, 100}
    };

    int obstacleCount = sizeof(obstacles) / sizeof(obstacles[0]);

    Rectangle corridorObstacles[] = {
        {0, 45, 420, 200},
        {580, 45, 420, 200},
        {59, 445, 32, 90},
        {91, 445, 43, 75},
        {381, 445, 40, 90},
        {584, 445, 40, 90},
        {868, 445, 44, 75},
        {914, 445, 31, 90},
        {55, 530, 917, 70}
    };

    int corridorObstacleCount =
        sizeof(corridorObstacles) / sizeof(corridorObstacles[0]);

    Rectangle libraryObstacles[] = {
        {110, 55, 200, 130},
        {685, 55, 225, 130},
        {420, 130, 165, 85},
        {330, 30, 40, 175},
        {635, 30, 45, 175},
        {920, 120, 35, 100},
        {170, 220, 25, 30},
        {135, 245, 150, 90},
        {75, 300, 65, 75},
        {750, 235, 40, 40},
        {720, 265, 190, 95},
        {750, 350, 40, 45},
        {845, 350, 40, 45},
        {80, 465, 120, 75},
        {810, 465, 115, 75},
        {935, 225, 30, 190},
        {25, 560, 415, 40},
        {560, 560, 415, 40},
        {375, 475, 50, 85},
        {585, 475, 50, 85}
    };

    int libraryObstacleCount =
        sizeof(libraryObstacles) / sizeof(libraryObstacles[0]);


    Rectangle livingRoomObstacles[] = {
        {75, 15, 165, 240}, // Fireplace collision area
        {480, 35, 70, 140}, // Wall clock collision area
        {240, 185, 80, 105}, // Left upper chair collision area
        {595, 135, 180, 90}, // Center wall cabinet collision area
        {830, 25, 115, 190}, // Right door collision area
        {930, 220, 70, 115}, // Right wall table collision area
        {380, 235, 260, 85}, // Center sofa collision area
        {290, 335, 90, 120}, // Left sofa chair collision area
        {415, 355, 185, 110}, // Center table collision area
        {640, 335, 95, 120}, // Right sofa chair collision area
        {35, 405, 175, 130}, // Piano collision area
        {15, 160, 65, 110}, // Left plant collision area
        {25, 325, 85, 95}, // Left lower table and plant
        {820, 455, 115, 110}, // Right gramophone table
        {930, 435, 65, 125} // Right plant collision area
    };


    int livingRoomObstacleCount =
        sizeof(livingRoomObstacles) / sizeof(livingRoomObstacles[0]);

    Rectangle bedroomObstacles[] = {
        {85, 25, 140, 175},
        {235, 35, 145, 165},
        {390, 25, 95, 90},
        {535, 120, 75, 85},
        {600, 115, 190, 245},
        {790, 120, 75, 85},
        {900, 30, 70, 205},
        {890, 315, 80, 140},
        {50, 425, 165, 110},
        {660, 435, 110, 90},
        {780, 435, 75, 75},
        {15, 255, 55, 90},
        {920, 455, 65, 75},
        {90, 250, 100, 110},
        {300, 250, 100, 110},
        {215, 270, 105, 100}
    };

    int bedroomObstacleCount =
        sizeof(bedroomObstacles) / sizeof(bedroomObstacles[0]);


    Rectangle kitchenObstacles[] = {
        {60, 25, 105, 205}, // Left cupboard
        {230, 145, 350, 85}, // Kitchen counter and cabinets
        {590, 125, 110, 110}, // Stove collision area
        {780, 95, 170, 150}, // Fireplace collision area
        {30, 265, 80, 105}, // Left small table collision area
        {900, 270, 75, 95}, // Right small table collision area
        {410, 290, 180, 125}, // Dining table collision area
        {470, 250, 55, 70}, // Top chair collision area
        {375, 315, 55, 95}, // Left chair collision area
        {590, 315, 55, 95}, // Right chair collision area
        {470, 405, 55, 65}, // Bottom chair collision area
        {25, 410, 235, 140}, // Barrels and boxes
        {775, 390, 145, 125}, // Right-side table
        {930, 390, 65, 155}, // Plant collision area
        {165, 85, 615, 65} // Upper wall and furniture barrier
    };

    int kitchenObstacleCount =
        sizeof(kitchenObstacles) / sizeof(kitchenObstacles[0]);


    Rectangle archiveObstacles[] = {
        {0, 0, 270, 420},       // Staircase collision area
        {0, 285, 55, 120},      // Plant collision area
        {270, 55, 30, 370},     // Left brick wall
        {410, 55, 30, 370},     // Right brick wall
        {390, 270, 95, 115},    // Fireplace collision area
        {445, 55, 65, 130},     // Clock collision area
        {530, 95, 135, 210},    // Wooden door
        {780, 75, 195, 285},    // Bookshelf cabinet
        {430, 355, 570, 245},  // Large desk
        {0, 420, 105, 150}      // Lower-left chest
    };

    int archiveObstacleCount =
        sizeof(archiveObstacles) / sizeof(archiveObstacles[0]);


    Rectangle letterArea = {775, 140, 185, 125};
    Rectangle exitArea = {398, 115, 212, 65};
    Rectangle libraryDoorArea = {435, 185, 130, 75};
    Rectangle libraryExitArea = {440, 535, 120, 65};
    Rectangle livingRoomDoorArea = {15, 185, 105, 75}; // New Corridor doors
    Rectangle bedroomDoorArea = {285, 185, 100, 75};
    Rectangle kitchenDoorArea = {625, 185, 105, 75};
    Rectangle archiveDoorArea = {875, 185, 110, 75};
    Rectangle roomExitArea = {435, 535, 130, 60}; // Return door inside new rooms
    Rectangle archiveExitArea = {353, 365, 30, 30};
    Rectangle archiveTableSearch = {385, 415, 50, 50};
    Rectangle fireplaceSearch = {120, 255, 100, 45}; // Living Room Search Areas
    Rectangle clockSearch = {325, 180, 55, 45};
    Rectangle centerTableSearch = {390, 440, 65, 55};
    Rectangle pianoSearch = {205, 455, 55, 55};
    Rectangle gramophoneSearch = {820, 430, 105, 25};
    Rectangle bedSearch = {615, 360, 160, 40}; // Bedroom Evidence Search Areas
    Rectangle wardrobeSearch = {90, 200, 125, 40};
    Rectangle dressingTableSearch = {240, 200, 130, 40};
    Rectangle refrigeratorSearch = {60, 230, 105, 35}; // Kitchen Evidence Search Areas
    Rectangle kitchenCabinetSearch = {230, 230, 350, 35};
    Rectangle stoveSearch = {590, 235, 110, 35};
    Rectangle evidenceAreas[6] = {bedSearch, wardrobeSearch, dressingTableSearch,
        refrigeratorSearch, kitchenCabinetSearch, stoveSearch};
    Rectangle clueArea = {145, 335, 140, 45}; // Library table search areas
    Rectangle rightTableArea = {720, 360, 190, 45};

    Rectangle diaryAreas[DIARY_COUNT] = { // Diary locations
        {115, 185, 185, 38},
        {695, 185, 195, 38},
        {75, 420, 135, 40},
        {805, 420, 130, 40}
    };

    const char *diaryTitles[DIARY_COUNT] = {
        "Old Diary - Volume 1",
        "Old Diary - Volume 2",
        "Old Diary - Volume 3",
        "Old Diary - Volume 4"
    };

    char diaryTexts[DIARY_COUNT][600] = {
        "I have lived in this mansion for many years, but lately its quiet halls have begun to feel unfamiliar. Every night I hear slow footsteps moving from one room to another. When I open the door, nobody is there. The servants say the old wooden floor makes strange sounds, but I know the footsteps are not coming from the floor. Someone is walking through this house when everyone is asleep.",
        "Last night I found a page missing from my father's journal. The remaining pages speak about a hidden room beneath the mansion. He believed that the room contained the answer to a secret that our family had protected for generations. I searched the study and the hallway, but found nothing. There is one word written again and again in the margin of this diary: GHOST. I do not understand why he was so afraid of that word.",
        "The library has become the strangest place in the entire house. Books are sometimes found open on tables even when nobody has entered the room. I also noticed that the old clock stops at the same moment every night. I tried to tell the others, but they laughed at me. I am certain that these events are connected. The truth is hidden somewhere among the books, and I must find it before it is too late.",
        "I finally understand why my father never wanted anyone to explore the lower part of the mansion. The secret was never about treasure or money. It was about something that happened many years ago, something that the family tried to erase from its history. If someone discovers the complete truth, the past will no longer remain buried. I have written everything I know here, hoping that one day someone will understand."
    };


    char pattern[] = "GHOST";
    bool letterOpened = false;
    bool letterRead = false;
    bool inCorridor = false;
    bool inLibrary = false;
    bool inLivingRoom = false; // Track additional room states
    bool inBedroom = false;
    bool inKitchen = false;
    bool inArchive = false;
    bool clueFound = false;
    bool clueOpened = false;
    bool nothingFoundOpened = false;
    bool livingRoomSearchOpened = false;
    bool codeHintOpened = false;
    bool codeFound = false;
    bool archiveCodeEntryOpened = false;
    bool archiveWrongCodeOpened = false;
    bool truthStoryOpened = false;
    bool truthCongratsOpened = false;
    char enteredCode[5] = "";
    bool bedroomEvidenceOpened = false; // Track collected evidence
    int selectedBedroomEvidence = -1;

    const char *evidenceTitles[6] = {
        "Hidden Letter", "Mansion Blueprint", "Brass Key",
        "Torn Photograph", "Hidden Document", "Secret Note"
    };

    const char *evidenceMessages[6] = {
        "A hidden letter is found under the bed. The owner was planning to escape.",
        "An old mansion blueprint is found. It shows the location of a hidden passage.",
        "A small brass key is found. It may unlock a hidden mechanism in the Secret Archive.",
        "A torn photograph is found inside the refrigerator.",
        "A hidden document is found inside the kitchen cabinet.",
        "A secret note is found near the stove."
    };

    bool evidenceListOpened = false;
    bool evidenceCollected[6] = {false, false, false, false, false, false};
    const char *evidenceNames[6] = {
        "Hidden Letter",
        "Mansion Blueprint",
        "Brass Key",
        "Empty",
        "Empty",
        "Empty"
    };

    
    Rectangle evidenceIcon = {800, 15, 85, 40};
    bool diaryOpened = false;
    bool diaryWarningOpened = false;
    int selectedDiary = -1;
    bool ghostFound = false; // Track GHOST discovery and unlocked rooms
    bool ghostMessageOpened = false;
    bool doorsUnlocked = false;
    bool archiveUnlocked = false;
    bool archiveMessageOpened = false;
    bool objectiveOpened = false;
    Rectangle objectiveIcon = {900, 15, 85, 40};
    while (!WindowShouldClose())
    {
        float movement = speed * GetFrameTime();
        Rectangle playerRect = {
            player.x, player.y,
            (float)playerSize, (float)playerSize
        };
        bool anyPanelOpen =
            letterOpened || clueOpened || archiveMessageOpened ||
            nothingFoundOpened ||
            livingRoomSearchOpened || codeHintOpened ||
            archiveCodeEntryOpened || archiveWrongCodeOpened || truthStoryOpened || truthCongratsOpened ||
            bedroomEvidenceOpened || evidenceListOpened ||
            diaryOpened || diaryWarningOpened ||
            ghostMessageOpened;
        if (!anyPanelOpen)
        {
            Rectangle *currentObstacles;
            int currentCount;
            if (inLibrary)
            {
                currentObstacles = libraryObstacles;
                currentCount = libraryObstacleCount;
            }
            else if (inCorridor)
            {
                currentObstacles = corridorObstacles;
                currentCount = corridorObstacleCount;
            }
            else if (inLivingRoom)
            {
                currentObstacles = livingRoomObstacles;
                currentCount = livingRoomObstacleCount;
            }
            else if (inBedroom)
            {
                currentObstacles = bedroomObstacles;
                currentCount = bedroomObstacleCount;
            }
            else if (inKitchen)
            {
                currentObstacles = kitchenObstacles;
                currentCount = kitchenObstacleCount;
            }
            else if (inArchive)
            {
                currentObstacles = archiveObstacles;
                currentCount = archiveObstacleCount;
            }
            else
            {
                currentObstacles = obstacles;
                currentCount = obstacleCount;
            }
            float oldX = player.x;
            if (IsKeyDown(KEY_LEFT))
                player.x -= movement;
            if (IsKeyDown(KEY_RIGHT))
                player.x += movement;
            playerRect.x = player.x;
            for (int i = 0; i < currentCount; i++)
            {
                if (CheckCollisionRecs(playerRect, currentObstacles[i]))
                {
                    player.x = oldX;
                    break;
                }
            }
            float oldY = player.y;
            if (IsKeyDown(KEY_UP))
                player.y -= movement;
            if (IsKeyDown(KEY_DOWN))
                player.y += movement;
            playerRect.x = player.x;
            playerRect.y = player.y;
            for (int i = 0; i < currentCount; i++)
            {
                if (CheckCollisionRecs(playerRect, currentObstacles[i]))
                {
                    player.y = oldY;
                    break;
                }
            }
        }
        if (player.x < 25)
            player.x = 25;
        if (player.x > 975 - playerSize)
            player.x = 975 - playerSize;
        if (inLibrary || inLivingRoom || inBedroom || inKitchen || inArchive)
        {
            if (player.y < 25)
                player.y = 25;
            if (player.y > 570 - playerSize)
                player.y = 570 - playerSize;
        }
        else if (inCorridor)
        {
            if (player.y < 250)
                player.y = 250;
            if (player.y > 575 - playerSize)
                player.y = 575 - playerSize;
        }
        else
        {
            if (player.y < 140)
                player.y = 140;
            if (player.y > 510 - playerSize)
                player.y = 510 - playerSize;
        }
        playerRect = (Rectangle){
            player.x, player.y,
            (float)playerSize, (float)playerSize
        };
        bool nearLetter = CheckCollisionRecs(playerRect, letterArea);
        bool nearExit = CheckCollisionRecs(playerRect, exitArea);
        bool nearLibraryDoor = CheckCollisionRecs(playerRect, libraryDoorArea);
        bool nearLibraryExit = CheckCollisionRecs(playerRect, libraryExitArea);
        bool nearClue = CheckCollisionRecs(playerRect, clueArea);
        bool nearRightTable = CheckCollisionRecs(playerRect, rightTableArea);
        bool nearLivingRoomDoor = // New room door checks
            CheckCollisionRecs(playerRect, livingRoomDoorArea);
        bool nearBedroomDoor =
            CheckCollisionRecs(playerRect, bedroomDoorArea);
        bool nearKitchenDoor =
            CheckCollisionRecs(playerRect, kitchenDoorArea);
        bool nearArchiveDoor =
            CheckCollisionRecs(playerRect, archiveDoorArea);
        bool nearArchiveExit =
            CheckCollisionRecs(playerRect, archiveExitArea);
        bool nearRoomExit =
            CheckCollisionRecs(playerRect, roomExitArea);
        bool nearArchiveTable =
            CheckCollisionRecs(playerRect, archiveTableSearch);
        bool nearFireplaceSearch = // Living Room Search Checks
            CheckCollisionRecs(playerRect, fireplaceSearch);
        bool nearClockSearch =
            CheckCollisionRecs(playerRect, clockSearch);
        bool nearCenterTableSearch =
            CheckCollisionRecs(playerRect, centerTableSearch);
        bool nearPianoSearch =
            CheckCollisionRecs(playerRect, pianoSearch);
        bool nearGramophoneSearch =
            CheckCollisionRecs(playerRect, gramophoneSearch);
        bool nearEvidence[6];
        for (int i = 0; i < 6; i++)
            nearEvidence[i] = CheckCollisionRecs(playerRect, evidenceAreas[i]);
        int nearDiary = -1;
        if (inLibrary)
        {
            for (int i = 0; i < DIARY_COUNT; i++)
            {
                if (CheckCollisionRecs(playerRect, diaryAreas[i]))
                {
                    nearDiary = i;
                    break;
                }
            }
        }
        if (letterOpened && (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_ESCAPE)))
        {
            letterOpened = false;
            letterRead = true;
        }
        else if (clueOpened && (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_ESCAPE)))
        {
            clueOpened = false;
        }
        else if (nothingFoundOpened && (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_ESCAPE)))
        {
            nothingFoundOpened = false;
        }
        else if (codeHintOpened && (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_ESCAPE)))
        {
            codeHintOpened = false;
            codeFound = true;
        }
        else if (archiveWrongCodeOpened && (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_ESCAPE)))
{
    archiveWrongCodeOpened = false;
    enteredCode[0] = '\0';
}
        else if (truthStoryOpened && (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_ESCAPE)))
{
    truthStoryOpened = false;
    truthCongratsOpened = true;
}
else if (truthCongratsOpened && (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_ESCAPE)))
{
    CloseWindow();
}
        else if (livingRoomSearchOpened && (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_ESCAPE)))
        {
            livingRoomSearchOpened = false;
        }
        else if (bedroomEvidenceOpened && (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_ESCAPE)))
        {
            bedroomEvidenceOpened = false;
            if (selectedBedroomEvidence >= 0 && selectedBedroomEvidence <= 2 && evidenceCollected[0] && evidenceCollected[1] && evidenceCollected[2])
            {
                selectedBedroomEvidence = 6;
                bedroomEvidenceOpened = true;
            }
            else if (selectedBedroomEvidence >= 3 && selectedBedroomEvidence <= 5 && evidenceCollected[3] && evidenceCollected[4] && evidenceCollected[5])
            {
                selectedBedroomEvidence = 7;
                bedroomEvidenceOpened = true;
            }
            else
            {
                selectedBedroomEvidence = -1;
                if (evidenceCollected[0] && evidenceCollected[1] && evidenceCollected[2] && evidenceCollected[3] && evidenceCollected[4] && evidenceCollected[5])
                {
                    archiveUnlocked = true;
                    archiveMessageOpened = true;
                }
            }
        }
        else if (diaryOpened && (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_ESCAPE)))
        {
            diaryOpened = false;
            selectedDiary = -1;
            if (ghostFound)
                ghostMessageOpened = true;
        }
        else if (diaryWarningOpened && (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_ESCAPE)))
        {
            diaryWarningOpened = false;
        }
        else if (ghostMessageOpened && (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_ESCAPE)))
        {
            ghostMessageOpened = false;
        }
        else if (archiveMessageOpened && (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_ESCAPE)))
        {
            archiveMessageOpened = false;
        }
        else if (!anyPanelOpen)
        {
            if (!inCorridor && !inLibrary && !inLivingRoom && !inBedroom && !inKitchen && nearLetter && IsKeyPressed(KEY_E)) // Letter interaction
            {
                letterOpened = true;
            }
            else if (inLivingRoom && IsKeyPressed(KEY_E)) // Living Room Search - Find code at the clock
            {
                if (nearClockSearch)
                    codeHintOpened = true;
                else if (nearFireplaceSearch || nearPianoSearch || nearGramophoneSearch)
                    livingRoomSearchOpened = true;
            }
            else if (inArchive && nearArchiveTable && IsKeyPressed(KEY_E) && codeFound) // Enter code at the Secret Archive table
            {
                enteredCode[0] = '\0';
                archiveCodeEntryOpened = true;
            }
            else if ((inBedroom || inKitchen) && IsKeyPressed(KEY_E)) // Bedroom and Kitchen Evidence Collection
            {
                int first = inBedroom ? 0 : 3;
                for (int i = first; i < first + 3; i++)
                {
                    if (nearEvidence[i] && !evidenceCollected[i])
                    {
                        selectedBedroomEvidence = i;
                        evidenceCollected[i] = true;
                        evidenceNames[i] = evidenceTitles[i];
                        bedroomEvidenceOpened = true;
                        break;
                    }
                }
            }
            else if (inLibrary && nearClue && IsKeyPressed(KEY_E)) // Left table search - Clue found
            {
                if (!clueFound)
                {
                    clueOpened = true;
                    clueFound = true;
                }
            }
            else if (inLibrary && nearRightTable && IsKeyPressed(KEY_E)) // Right table search - Nothing found
            {
                nothingFoundOpened = true;
            }
            else if (inLibrary && nearDiary != -1 && IsKeyPressed(KEY_E)) // Diary search
            {
                if (!clueFound)
                {
                    diaryWarningOpened = true;
                }
                else
                {
                    selectedDiary = nearDiary;
                    diaryOpened = true;
                    matchPosition = -1;
                    KMP( diaryTexts[selectedDiary], pattern, (int)strlen(diaryTexts[selectedDiary]), (int)strlen(pattern) );
                    if (matchPosition != -1) // UNLOCK DOORS AFTER FINDING GHOST
                    {
                        ghostFound = true;
                        doorsUnlocked = true;
                    }
                }
            }
        }
        if (archiveCodeEntryOpened) // Secret Archive code entry
        {
            int key = GetCharPressed();
            while (key > 0)
            {
                int len = (int)strlen(enteredCode);
                if (key >= '0' && key <= '9' && len < 4)
                {
                    enteredCode[len] = (char)key;
                    enteredCode[len + 1] = '\0';
                }
                key = GetCharPressed();
            }
            int len = (int)strlen(enteredCode);
            if (IsKeyPressed(KEY_BACKSPACE) && len > 0)
                enteredCode[len - 1] = '\0';
            if (IsKeyPressed(KEY_ENTER))
            {
                archiveCodeEntryOpened = false;
                if (strcmp(enteredCode, "1913") == 0)
                    truthStoryOpened = true;
                else
                    archiveWrongCodeOpened = true;
            }
        }
        if (!anyPanelOpen && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            Vector2 mouse = GetMousePosition();
            if (CheckCollisionPointRec(mouse, objectiveIcon))
                objectiveOpened = !objectiveOpened;
            if (ghostFound && CheckCollisionPointRec(mouse, evidenceIcon)) // Evidence icon becomes available after finding GHOST
                evidenceListOpened = !evidenceListOpened;
        }
        if (objectiveOpened && IsKeyPressed(KEY_ESCAPE))
            objectiveOpened = false;
        if (evidenceListOpened && IsKeyPressed(KEY_ESCAPE))
            evidenceListOpened = false;
        if (!inCorridor && !inLibrary && !inLivingRoom && !inBedroom && !inKitchen && nearExit && IsKeyPressed(KEY_E) && !anyPanelOpen && letterRead)
        {
            inCorridor = true;
            player = (Vector2){480, 500};
        }
        if (inCorridor && nearLibraryDoor && IsKeyPressed(KEY_E) && !anyPanelOpen) // Enter Library
        {
            inCorridor = false;
            inLibrary = true;
            player = (Vector2){485, 490};
        }
        if (inLibrary && nearLibraryExit && IsKeyPressed(KEY_E) && !anyPanelOpen) // Return from Library
        {
            inLibrary = false;
            inCorridor = true;
            player = (Vector2){485, 260};
        }
        if (inCorridor && doorsUnlocked && nearLivingRoomDoor && IsKeyPressed(KEY_E) && !anyPanelOpen) // Enter Living Room
        {
            inCorridor = false;
            inLivingRoom = true;
            player = (Vector2){485, 470};
        }
        if (inCorridor && doorsUnlocked && nearBedroomDoor && IsKeyPressed(KEY_E) && !anyPanelOpen) // Enter Bedroom
        {
            inCorridor = false;
            inBedroom = true;
            player = (Vector2){485, 470};
        }
        if (inCorridor && doorsUnlocked && nearKitchenDoor && IsKeyPressed(KEY_E) && !anyPanelOpen) // Enter Kitchen
        {
            inCorridor = false;
            inKitchen = true;
            player = (Vector2){485, 500};
        }
        if (inCorridor && archiveUnlocked && nearArchiveDoor && IsKeyPressed(KEY_E) && !anyPanelOpen) // Enter Secret Archive - fifth door
        {
            inCorridor = false;
            inArchive = true;
            player = (Vector2){320, 455};
        }
        if (inLivingRoom && nearRoomExit && IsKeyPressed(KEY_E) && !anyPanelOpen) // Return from Living Room
        {
            inLivingRoom = false;
            inCorridor = true;
            player = (Vector2){55, 250};
        }
        if (inBedroom && nearRoomExit && IsKeyPressed(KEY_E) && !anyPanelOpen) // Return from Bedroom
        {
            inBedroom = false;
            inCorridor = true;
            player = (Vector2){320, 250};
        }
        if (inKitchen && nearRoomExit && IsKeyPressed(KEY_E) && !anyPanelOpen) // Return from Kitchen
        {
            inKitchen = false;
            inCorridor = true;
            player = (Vector2){660, 250};
        }
        if (inArchive && nearArchiveExit && IsKeyPressed(KEY_E) && !anyPanelOpen) // Return from Secret Archive
        {
            inArchive = false;
            inCorridor = true;
            player = (Vector2){920, 250};
        }
        BeginDrawing();
        ClearBackground(BLACK);
        if (!inCorridor && !inLibrary && !inLivingRoom && !inBedroom && !inKitchen && !inArchive)
        {
            DrawTexturePro( room, (Rectangle){0, 0, room.width, room.height}, (Rectangle){0, 0, 1000, 600}, (Vector2){0, 0}, 0, WHITE );
            DrawTexturePro( playerImage, (Rectangle){0, 0, playerImage.width, playerImage.height}, (Rectangle){player.x - 10, player.y - 32, 50, 65}, (Vector2){0, 0}, 0, WHITE );
            if (nearLetter && !letterOpened)
                DrawPrompt(font, "Press E to read the letter");
            if (nearExit && !letterOpened)
            {
                if (!letterRead)
                    DrawPrompt(font, "Find the clue before leaving!");
                else
                    DrawPrompt(font, "Press E to Exit");
            }
            if (letterOpened) // Letter panel
            {
                DrawPanel((Color){216, 195, 154, 255});
                DrawRectangleLinesEx( (Rectangle){165, 80, 670, 440}, 2, (Color){130, 90, 55, 255} );
                DrawTextEx( font, "A Hidden Message", (Vector2){365, 115}, 34, 1, (Color){75, 40, 25, 255} );
                DrawTextEx( font, "Do not trust everything you see here.", (Vector2){205, 195}, 23, 1, (Color){55, 40, 30, 255} );
                DrawTextEx( font, "The answers you seek are hidden inside the", (Vector2){205, 250}, 23, 1, (Color){55, 40, 30, 255} );
                DrawTextEx( font, "Library. Look for the old diary on the bookshelf.", (Vector2){205, 285}, 23, 1, (Color){55, 40, 30, 255} );
                DrawTextEx( font, "And remember...", (Vector2){205, 365}, 25, 1, (Color){75, 40, 25, 255} );
                DrawTextEx( font, "The truth is closer than you think.", (Vector2){205, 410}, 27, 1, (Color){100, 35, 25, 255} );
                DrawTextEx( font, "Press E to close", (Vector2){420, 485}, 20, 1, (Color){75, 40, 25, 255} );
            }
        }
        else if (inCorridor)
        {
            DrawTexturePro( corridor, (Rectangle){0, 0, corridor.width, corridor.height}, (Rectangle){0, 0, 1000, 600}, (Vector2){0, 0}, 0, WHITE );
            DrawTexturePro( playerImage, (Rectangle){0, 0, playerImage.width, playerImage.height}, (Rectangle){player.x - 10, player.y - 32, 50, 65}, (Vector2){0, 0}, 0, WHITE );
            if (nearLibraryDoor)
                DrawPrompt(font, "Press E to Enter Library");
            if (nearLivingRoomDoor || nearBedroomDoor || nearKitchenDoor)
            {
                if (doorsUnlocked)
                    DrawPrompt(font, "Press E to Enter Room");
                else
                    DrawPrompt(font, "Door is Locked");
            }
            if (nearArchiveDoor)
            {
                if (archiveUnlocked)
                    DrawPrompt(font, "Press E to Enter Secret Archive");
                else
                    DrawPrompt(font, "Secret Archive is Locked");
            }
        }
        else if (inLivingRoom || inBedroom || inKitchen)
        {
            Texture2D currentRoom;
            if (inLivingRoom)
                currentRoom = livingRoom;
            else if (inBedroom)
                currentRoom = bedroom;
            else
                currentRoom = kitchen;
            DrawTexturePro( currentRoom, (Rectangle){0, 0, currentRoom.width, currentRoom.height}, (Rectangle){0, 0, 1000, 600}, (Vector2){0, 0}, 0, WHITE );
            DrawTexturePro( playerImage, (Rectangle){0, 0, playerImage.width, playerImage.height}, (Rectangle){player.x - 10, player.y - 32, 50, 65}, (Vector2){0, 0}, 0, WHITE );
            if (inLivingRoom && (nearFireplaceSearch || nearClockSearch || nearPianoSearch || nearGramophoneSearch) && !livingRoomSearchOpened && !codeHintOpened && !truthStoryOpened) // Living Room Search Prompt
            {
                DrawPrompt(font, "Press E to Search");
            }
            if ((inBedroom || inKitchen) && !bedroomEvidenceOpened) // Evidence Search Prompt
            {
                int first = inBedroom ? 0 : 3;
                for (int i = first; i < first + 3; i++)
                    if (nearEvidence[i] && !evidenceCollected[i])
                        DrawPrompt(font, "Press E to Collect Evidence");
            }
            if ((inBedroom || inKitchen) && bedroomEvidenceOpened && selectedBedroomEvidence >= 0) // Evidence Message Panel
            {
                int selected = selectedBedroomEvidence;
                bool complete = selected == 6 || selected == 7;
                const char *title = selected == 6 ? "Bedroom Evidence Complete" :
                                    selected == 7 ? "Kitchen Evidence Complete" : evidenceTitles[selected];
                const char *message = complete ? "All evidence in this room has been collected!" : evidenceMessages[selected];
                DrawRectangle(0, 0, 1000, 600, Fade(BLACK, 0.85f));
                Rectangle panel = complete ? (Rectangle){235, 205, 530, 190} : (Rectangle){150, 65, 700, 470};
                DrawRectangleRec(panel, complete ? (Color){38, 31, 28, 245} : (Color){216, 195, 154, 255});
                DrawRectangleLinesEx(panel, complete ? 3 : 4, complete ? GOLD : (Color){95, 60, 35, 255});
                DrawTextEx(font, title, complete ? (Vector2){300, 225} : (Vector2){330, 125}, complete ? 27 : 32, 1, complete ? (Color){255, 220, 150, 255} : (Color){75, 40, 25, 255});
                DrawWrappedText(font, message, complete ? 285 : 210, complete ? 285 : 235, complete ? 22 : 24, 1, complete ? 430 : 580, complete ? RAYWHITE : (Color){55, 40, 30, 255});
                DrawTextEx(font, complete ? "Collection Complete" : "Evidence Collected", complete ? (Vector2){390, 325} : (Vector2){380, 390}, complete ? 18 : 23, 1, complete ? (Color){210, 190, 160, 255} : (Color){90, 55, 25, 255});
                DrawTextEx(font, "Press E to close", complete ? (Vector2){410, 355} : (Vector2){410, 450}, complete ? 18 : 20, 1, complete ? (Color){210, 190, 160, 255} : (Color){75, 40, 25, 255});
            }
            if ((inLivingRoom || inBedroom || inKitchen) && nearRoomExit)
                DrawPrompt(font, "Press E to Return");
            if (inLivingRoom && codeHintOpened) // Living Room Secret Code Panels
            {
                DrawPanel((Color){216, 195, 154, 255});
                DrawTextEx(font, "Secret Code Found", (Vector2){350, 160}, 32, 1, (Color){75, 40, 25, 255});
                DrawTextEx(font, "1913", (Vector2){445, 265}, 48, 2, (Color){100, 35, 25, 255});
                DrawTextEx(font, "Remember this code for the Secret Archive.", (Vector2){245, 350}, 21, 1, (Color){55, 40, 30, 255});
                DrawTextEx(font, "Press E to close", (Vector2){410, 440}, 20, 1, (Color){75, 40, 25, 255});
            }
            if (inLivingRoom && livingRoomSearchOpened) // Living Room Nothing Found Panel
            {
                DrawPanel((Color){216, 195, 154, 255});
                DrawTextEx( font, "Nothing Found", (Vector2){365, 180}, 34, 1, (Color){75, 40, 25, 255} );
                DrawTextEx( font, "There is nothing useful here.", (Vector2){290, 270}, 24, 1, (Color){55, 40, 30, 255} );
                DrawTextEx( font, "Press E to close", (Vector2){410, 440}, 20, 1, (Color){75, 40, 25, 255} );
            }
        }
        else if (inLibrary)
        {
            DrawTexturePro( library, (Rectangle){0, 0, library.width, library.height}, (Rectangle){0, 0, 1000, 600}, (Vector2){0, 0}, 0, WHITE );
            DrawTexturePro( playerImage, (Rectangle){0, 0, playerImage.width, playerImage.height}, (Rectangle){player.x - 10, player.y - 32, 50, 65}, (Vector2){0, 0}, 0, WHITE ); // Draw player sprite
            if ((nearClue && !clueFound) || nearRightTable) // Table search prompts
            {
                DrawPrompt(font, "Press E to Search");
            }
            else if (nearDiary != -1 && !diaryOpened && !diaryWarningOpened)
            {
                DrawPrompt(font, "Press E to Search");
            }
            if (nearLibraryExit && !clueOpened && !nothingFoundOpened && !diaryOpened && !diaryWarningOpened)
            {
                DrawPrompt(font, "Press E to Return");
            }
            if (clueOpened) // Clue panel - Left table
            {
                DrawPanel((Color){216, 195, 154, 255});
                DrawTextEx( font, "A Forgotten Note", (Vector2){365, 115}, 32, 1, (Color){75, 40, 25, 255} );
                DrawWrappedText( font, "Search for the word GHOST in the old diaries. Find this word to uncover the hidden truth.", 205, 225, 24, 1, 590, (Color){55, 40, 30, 255} );
                DrawTextEx( font, "Press E to close", (Vector2){420, 440}, 20, 1, (Color){75, 40, 25, 255} );
            }
            if (nothingFoundOpened) // Nothing Found panel - Right table
            {
                DrawPanel((Color){216, 195, 154, 255});
                DrawTextEx( font, "Nothing Found", (Vector2){365, 180}, 34, 1, (Color){75, 40, 25, 255} );
                DrawTextEx( font, "There is nothing useful on this table.", (Vector2){250, 270}, 24, 1, (Color){55, 40, 30, 255} );
                DrawTextEx( font, "Press E to close", (Vector2){410, 440}, 20, 1, (Color){75, 40, 25, 255} );
            }
            if (diaryWarningOpened) // Warning before finding clue
            {
                DrawRectangle( 0, 0, 1000, 600, Fade(BLACK, 0.8f) );
                DrawRectangle( 220, 200, 560, 190, (Color){45, 35, 30, 255} );
                DrawRectangleLinesEx( (Rectangle){220, 200, 560, 190}, 3, GOLD );
                DrawTextEx( font, "Find the missing clue first.", (Vector2){325, 295}, 23, 1, GOLD );
                DrawTextEx( font, "Press E to close", (Vector2){405, 345}, 19, 1, RAYWHITE );
            }
            if (diaryOpened && selectedDiary >= 0) // Diary panel
            {
                DrawRectangle( 0, 0, 1000, 600, Fade(BLACK, 0.88f) );
                DrawRectangle( 100, 65, 800, 470, (Color){216, 195, 154, 255} );
                DrawRectangleLinesEx( (Rectangle){100, 65, 800, 470}, 4, (Color){95, 60, 35, 255} );
                DrawTextEx( font, diaryTitles[selectedDiary], (Vector2){145, 95}, 30, 1, (Color){75, 40, 25, 255} );
                DrawWrappedText( font, diaryTexts[selectedDiary], 145, 165, 22, 1, 710, (Color){55, 40, 30, 255} );
                if (matchPosition != -1)
                {
                    DrawTextEx( font, "KMP Search: GHOST FOUND!", (Vector2){145, 435}, 23, 1, (Color){120, 35, 25, 255} );
                }
                else
                {
                    DrawTextEx( font, "KMP Search: GHOST NOT FOUND.", (Vector2){145, 435}, 23, 1, (Color){75, 40, 25, 255} );
                }
                DrawTextEx( font, "Press E to close", (Vector2){410, 485}, 20, 1, (Color){75, 40, 25, 255} );
            }
            if (ghostMessageOpened) // GHOST FOUND MESSAGE
            {
                DrawPanel((Color){216, 195, 154, 255});
                DrawTextEx( font, "A Hidden Warning", (Vector2){365, 115}, 34, 1, (Color){75, 40, 25, 255} );
                DrawWrappedText( font, "You have found the word they feared. The remaining doors in the Corridor are now unlocked. Search the mansion carefully. The truth is waiting inside.", 205, 210, 24, 1, 590, (Color){55, 40, 30, 255} );
                DrawTextEx( font, "Press E to close", (Vector2){420, 440}, 20, 1, (Color){75, 40, 25, 255} );
            }
        }
        else if (inArchive)
        {
            DrawTexturePro( archive, (Rectangle){0, 0, archive.width, archive.height}, (Rectangle){0, 0, 1000, 600}, (Vector2){0, 0}, 0, WHITE );
            DrawTexturePro(playerImage, (Rectangle){0, 0, playerImage.width, playerImage.height}, (Rectangle){player.x - 10, player.y - 32, 50, 65}, (Vector2){0, 0}, 0, WHITE);
            if (nearArchiveTable && !archiveCodeEntryOpened && !archiveWrongCodeOpened && !truthStoryOpened)
                DrawPrompt(font, codeFound ? "Press E to Enter Code" : "Find the Code in Living Room");
            if (nearArchiveExit && !archiveCodeEntryOpened && !archiveWrongCodeOpened && !truthStoryOpened)
                DrawPrompt(font, "Press E to Return to Corridor");
            if (archiveCodeEntryOpened)
            {
                DrawPanel((Color){216, 195, 154, 255});
                DrawTextEx(font, "Enter Secret Code", (Vector2){350, 170}, 32, 1, (Color){75, 40, 25, 255});
                DrawTextEx(font, TextFormat("Code: %s", enteredCode), (Vector2){400, 270}, 30, 1, (Color){55, 40, 30, 255});
                DrawTextEx(font, "Press ENTER to submit", (Vector2){365, 350}, 22, 1, (Color){75, 40, 25, 255});
                DrawTextEx(font, "Don't know the code? Search the mansion carefully.", (Vector2){205, 405}, 19, 1, (Color){75, 40, 25, 255});
            }
            if (archiveWrongCodeOpened)
            {
                DrawPanel((Color){216, 195, 154, 255});
                DrawTextEx(font, "Wrong Code!", (Vector2){390, 220}, 32, 1, RED);
                DrawTextEx(font, "Try Again", (Vector2){420, 290}, 24, 1, (Color){55, 40, 30, 255});
                DrawTextEx(font, "Press E to Exit", (Vector2){410, 440}, 20, 1, (Color){75, 40, 25, 255});
               }
           if (truthStoryOpened)
{
    DrawPanel((Color){216, 195, 154, 255});
    DrawTextEx(font, "The Truth", (Vector2){390, 115}, 34, 1, (Color){75, 40, 25, 255});
    DrawWrappedText(font, "This is not a ghost's mansion. The person who lived here has disappeared. He left behind many hidden treasures inside this mansion. Because of these mysterious treasures, people started calling this place the Ghost Mansion. But there is no ghost here. The real mystery is the missing owner and the hidden treasures.", 210, 200, 23, 1, 580, (Color){55, 40, 30, 255});
    DrawTextEx(font, "Press E to continue", (Vector2){395, 460}, 20, 1, (Color){75, 40, 25, 255});
}
if (truthCongratsOpened)
{
    DrawRectangle(0, 0, 1000, 600, Fade(BLACK, 0.85f));
    Rectangle panel = {220, 185, 560, 230};
    DrawRectangleRec(panel, (Color){45, 65, 55, 255});
    DrawRectangleLinesEx(panel, 4, GOLD);
    DrawTextEx(font, "CONGRATULATIONS!", (Vector2){305, 235}, 34, 1, (Color){255, 220, 150, 255});
    DrawTextEx(font, "You Found the Truth!", (Vector2){310, 305}, 30, 1, RAYWHITE);
    DrawTextEx(font, "Press E to close", (Vector2){410, 365}, 20, 1, (Color){220, 210, 190, 255});
}
        }
        if (archiveMessageOpened)
        {
            DrawPanel((Color){216, 195, 154, 255});
            DrawTextEx(font, "SECRET ARCHIVE UNLOCKED", (Vector2){285, 155}, 32, 1, (Color){75, 40, 25, 255});
            DrawWrappedText(font, "You have collected all six pieces of evidence. The fifth door in the Corridor is now unlocked.", 220, 250, 24, 1, 560, (Color){55, 40, 30, 255});
            DrawTextEx(font, "Press E to close", (Vector2){410, 440}, 20, 1, (Color){75, 40, 25, 255});
        }
        if (!letterOpened && !clueOpened && !nothingFoundOpened && !livingRoomSearchOpened && !codeHintOpened && !archiveCodeEntryOpened && !archiveWrongCodeOpened && !truthStoryOpened && !bedroomEvidenceOpened && !diaryOpened && !diaryWarningOpened && !ghostMessageOpened && !archiveMessageOpened)
        {
            DrawRectangleRec( objectiveIcon, (Color){40, 35, 30, 255} );
            DrawRectangleLinesEx(objectiveIcon, 2, GOLD);
            DrawTextEx( font, "OBJ", (Vector2){920, 23}, 22, 1, RAYWHITE );
            if (objectiveOpened)
            {
                DrawRectangle( 620, 65, 365, 110, Fade(BLACK, 0.95f) );
                DrawRectangleLines( 620, 65, 365, 110, GOLD );
                DrawTextEx( font, "OBJECTIVE", (Vector2){640, 78}, 23, 1, GOLD );
                const char *objectiveText;
                if (!letterRead)
                    objectiveText = "Read the letter in the Entrance Hall.";
                else if (!clueFound)
                    objectiveText = "Search the Library for a clue.";
                else if (!ghostFound)
                    objectiveText = "Search the old diaries for GHOST.";
                else
                    objectiveText = "Explore the unlocked doors.";
                DrawTextEx( font, objectiveText, (Vector2){640, 120}, 19, 1, RAYWHITE );
            }
        }
        if (ghostFound && !letterOpened && !clueOpened && !nothingFoundOpened && !livingRoomSearchOpened && !codeHintOpened && !archiveCodeEntryOpened && !archiveWrongCodeOpened && !truthStoryOpened && !bedroomEvidenceOpened && !diaryOpened && !diaryWarningOpened && !ghostMessageOpened && !archiveMessageOpened) // This icon appears only after GHOST is found.
        {
            DrawRectangleRec(evidenceIcon, (Color){40, 35, 30, 255});
            DrawRectangleLinesEx(evidenceIcon, 2, GOLD);
            DrawTextEx( font, "EVIDENCE", (Vector2){805, 23}, 17, 1, RAYWHITE );
        }
        if (evidenceListOpened) // Evidence list panel
        {
            DrawPanel((Color){216, 195, 154, 255});
            DrawTextEx( font, "EVIDENCE COLLECTION", (Vector2){315, 100}, 30, 1, (Color){75, 40, 25, 255} );
            for (int i = 0; i < 6; i++)
            {
                int itemY = 165 + i * 48;
                DrawTextEx( font, TextFormat("%d.", i + 1), (Vector2){230, (float)itemY}, 25, 1, (Color){75, 40, 25, 255} );
                if (evidenceCollected[i])
                {
                    DrawTextEx( font, evidenceNames[i], (Vector2){285, (float)itemY}, 23, 1, (Color){55, 40, 30, 255} );
                }
                else
                {
                    DrawTextEx( font, "Empty", (Vector2){285, (float)itemY}, 23, 1, (Color){110, 95, 80, 255} );
                }
            }
            DrawTextEx( font, "Press ESC to close", (Vector2){400, 475}, 20, 1, (Color){75, 40, 25, 255} );
        }
        EndDrawing();
    }
    UnloadTexture(room);
    UnloadTexture(corridor);
    UnloadTexture(library);
    UnloadTexture(livingRoom);
    UnloadTexture(bedroom);
    UnloadTexture(kitchen);
    UnloadTexture(archive);
    UnloadTexture(playerImage);
    if (customFont)
        UnloadFont(font);
    CloseWindow();
    return 0;
}
