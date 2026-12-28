// What to do now, in one line on the map (--improve goal, enhance.h).
// The story keeps a number: the chapter's thousand and a step, that the
// scripts move on. The Bucket Knight's clues go by the same number, in fewer
// and darker words.
#include "enhance.h"
#include "game/gamflags.h"
#include "unk/0020ED9C.h"

enum { CHAPTER = 1000, NIGHT = 5500 };      // the night of the Funeral counts from there

struct Goal { short step; const char *line; };
static const Goal kGoals[] = {
    // The Little Princess
    {1000, "Follow the road, and the boy"},
    {1004, "Look inside the shed to the east"},
    {1005, "Follow the boy to the orphanage"},
    {1006, "Go around the wall: there is a back door"},
    {1007, "Go in by the front door"},
    {1009, "Follow the boy upstairs"},
    {1013, "Follow the boy through the ground floor"},
    {1015, "Climb to the attic, and read the book there"},
    {1019, "Go down to the inner court"},
    // The Unlucky Clover Field
    {2000, "Get free, and look around the room"},
    {2003, "Go up to the door of the Aristocrat Club"},
    {2005, "Follow the green butterfly to the Passenger Hall"},
    {2009, "Offer the green butterfly at the Club's door"},
    {2011, "Get the scissors in Sector 8, free the dog in Sector 9"},
    {2015, "Look for a butterfly: Brown can find the clover keys"},
    {2018, "In Room 11: let Brown follow the butterfly box"},
    {2020, "Follow the blue butterfly"},
    {2024, "Offer the blue butterfly at the Club's door"},
    // Sir Peter
    {3000, "Read the letter in the Filthy Room"},
    {3006, "Let Brown follow the letter, up to the outer deck"},
    {3009, "Go back to Sector 8: the gate can be opened"},
    {3011, "Read the letter beside the gate in Sector 8"},
    {3012, "Catch Sir Peter: Brown can follow his bag"},
    {3023, "Get the sack in the Sector 7 cargo hold"},
    {3024, "Offer the sack at the Club's door"},
    // The Rag Princess: the lost bear
    {4007, "Look for the bear: ask the girl in Sector 8"},
    {4010, "See the hurt girl in the sick room"},
    {4012, "Go back to the sewing room in Sector 8"},
    {4013, "Take the lift in Sector 6"},
    {4015, "No power: see the generator in Sector 11"},
    {4016, "Find the generator's lever: look in the pantry"},
    {4018, "The power is back: take the lift in Sector 6"},
    {4020, "Cross the stairways to the lift of Sector 13"},
    {4025, "Offer the bear at the Club's door"},
    // The Funeral
    {5000, "Call Brown to be untied, then go to the hall"},
    {5004, "Go to the headmaster's room"},
    {5005, "Talk to everyone in the orphanage"},
    {5006, "Go to the hall"},
    {5500, "Beat 2 rats, 2 pigs and 2 goats to open the court"},
    {5504, "Go out to the inner court"},
    {5505, "Look for Brown, up in the attic"},
    // Stray Dog and the Lying Princess
    {6000, "Go down to the hall, and to the classroom"},
    {6007, "Talk to everyone in the classroom"},
    {6011, "Go back to the hall, to the front door"},
    {6014, "Leave by the front door"},
    {6015, "Do not kill him: when he kneels, USE the gun"},
    // Once Upon a Time
    {7000, "Look around, and leave when you are ready"},
    {7003, "Go out of the gate, to the shed on the road"},
    // The Gingerbread House
    {8000, "Follow the man to the house"},
    {8004, "Go down to the basement"},
    {8005, "Get the bear from the top of the cabinet"},
    {8007, "Follow the girl out, and give her the bear"},
    // The Bird of Happiness
    {10000, "Go out and listen to the girls"},
    {10004, "Pick up the red feather: Brown can follow it"},
    {10008, "Talk to the girls in the passage"},
    {10009, "Open the box in Room 26: it takes three numbers"},
    {10010, "Brown can find the rest of the torn paper"},
    {10012, "Three torn papers, then the box in Room 26 again"},
    {10014, "Take the paper on the sofa"},
    // The Goat Sisters
    {11000, "Let Brown follow the pencil to the love letters"},
    {11004, "Take the last letter to the store in Sector 14"},
    {11005, "Find the other half in the Aristocrats' luggage room"},
    {11006, "Look at the clock in the luggage room"},
    {11007, "Take the paper beside the goat"},
    // The Mermaid Princess
    {12000, "Go down the stairs, and talk to the girls"},
    {12003, "Pick up the scale: Brown can follow the smell"},
    {12005, "Beat the mermaid in the central cargo hold"},
    {12008, "Look inside the fish tank"},
};

static int chapterOf(int step) { return step >= NIGHT && step < 6000 ? NIGHT : step / CHAPTER * CHAPTER; }

void ror_enhance_goal()
{
    if (g_enhance.goal == 0.0f || D_007A4440.m_varBufA == 0) return;
    const int step = ((const GamSysWork *)D_007A4440.m_varBufA)->m_storyStep;
    const char *line = 0;
    for (unsigned int i = 0; i < sizeof kGoals / sizeof kGoals[0]; i++)
        if (kGoals[i].step <= step && chapterOf(kGoals[i].step) == chapterOf(step)) line = kGoals[i].line;
    if (line != 0) ror_map_goal(line);
}
