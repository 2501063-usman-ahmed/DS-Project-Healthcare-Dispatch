// Intelligent Healthcare Decision Support and Emergency Dispatch
// Data Structures Lab - Semester Project (Topic 6, Healthcare AI)
//
// This file is the SFML GUI. All the real work is done by EmergencySystem,
// which uses our five data structures. This file only draws things and reacts to clicks.
//
// The four screens follow one emergency from start to end:
//   1. Call Center     - a caller gives name, age, address and area -> call waits in the QUEUE
//   2. Assessment      - the operator asks the DECISION TREE questions -> severity 1-10
//   3. Live Dispatch   - the AVL TREE decides who gets the next free ambulance, the GRAPH
//                        (Dijkstra on a real map of Islamabad) gives the route, ambulances move
//   4. Patient Records - the HASH TABLE finds any patient by ID

#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include "EmergencySystem.h"
#include "GuiWidgets.h"
#include "InputHelper.h"
using namespace std;

// Visual Studio only: tells it which SFML library files to link
#ifdef _MSC_VER
    #ifdef _DEBUG
        #pragma comment(lib, "sfml-graphics-d.lib")
        #pragma comment(lib, "sfml-window-d.lib")
        #pragma comment(lib, "sfml-system-d.lib")
    #else
        #pragma comment(lib, "sfml-graphics.lib")
        #pragma comment(lib, "sfml-window.lib")
        #pragma comment(lib, "sfml-system.lib")
    #endif
#endif

const int WINDOW_WIDTH = 1200;
const int WINDOW_HEIGHT = 700;

const int SCREEN_CALLS = 0;
const int SCREEN_ASSESS = 1;
const int SCREEN_DISPATCH = 2;
const int SCREEN_RECORDS = 3;

// ---------------------------------------------------------------- colours (all in one place)

const sf::Color BACKGROUND_COLOR(241, 245, 249);
const sf::Color SIDEBAR_COLOR(15, 23, 42);
const sf::Color SIDEBAR_LIGHT_COLOR(30, 41, 59);
const sf::Color CARD_COLOR(255, 255, 255);
const sf::Color BORDER_COLOR(226, 232, 240);
const sf::Color TEXT_COLOR(15, 23, 42);
const sf::Color MUTED_TEXT_COLOR(100, 116, 139);
const sf::Color BLUE(37, 99, 235);
const sf::Color GREEN(22, 163, 74);
const sf::Color RED(220, 38, 38);
const sf::Color ORANGE(234, 88, 12);
const sf::Color AMBER(202, 138, 4);
const sf::Color GREY(100, 116, 139);
const sf::Color PURPLE(124, 58, 237);

// ---------------------------------------------------------------- layout (a simple grid)

const float SIDEBAR_WIDTH = 200;
const float HEADER_HEIGHT = 64;
const float STATUS_BAR_TOP = 660;
const float CONTENT_TOP = 84;
const float CONTENT_BOTTOM = 644;
const float GAP = 16;                  // space between cards
const float LEFT_X = 224;              // left column (forms and lists)
const float LEFT_WIDTH = 320;
const float RIGHT_X = 560;             // right column (map and tables)
const float RIGHT_WIDTH = 616;
const float FORM_X = LEFT_X + 20;      // inputs inside the left cards

// the Islamabad map picture (600 x 480 pixels) inside the right card
const float MAP_X = RIGHT_X + 8;
const float MAP_Y = CONTENT_TOP + 48;
const float MAP_WIDTH = 600;
const float MAP_HEIGHT = 480;

const int ROWS_PER_PAGE = 10;          // patient records table

// ---------------------------------------------------------------- global objects

EmergencySystem hospitalSystem;
sf::Font mainFont;
sf::Font boldFont;
sf::Texture mapTexture;                // real map of Islamabad (OpenStreetMap)
bool mapPictureLoaded = false;
int currentScreen = SCREEN_CALLS;
string statusMessage = "";
bool statusIsError = false;
TextBox* activeBox = nullptr;
int mouseX = 0;                        // current mouse position (for the hover effect)
int mouseY = 0;

int selectedLocation = -1;             // area clicked on the map for a new call
int searchedPatientId = -1;            // patient found by Search on the records screen
int recordsPage = 0;
int questionsAnswered = 0;
int priorityOrder[MAX_PATIENTS];       // waiting patients, most critical first (filled from the AVL tree)

// the answers given in the assessment, shown in the "Answers" card
const int MAX_HISTORY = 10;
string historyQuestions[MAX_HISTORY];
bool historyAnswers[MAX_HISTORY];
int historyCount = 0;

// side menu
Button callsTabButton, assessTabButton, dispatchTabButton, recordsTabButton, saveButton;

// call center screen
TextBox nameBox, ageBox, addressBox;
Button addCallButton, answerCallButton, previousAreaButton, nextAreaButton;

// assessment screen
Button yesButton, noButton, restartButton, dispatchButton, emptyAnswerButton;

// live dispatch screen
Button dispatchNowButton;

// records screen
TextBox patientIdBox, newSeverityBox;
Button searchButton, updateButton, deleteButton, previousPageButton, nextPageButton;

TextBox* allBoxes[5] = { &nameBox, &ageBox, &addressBox, &patientIdBox, &newSeverityBox };

// ---------------------------------------------------------------- small helpers

// Shows a message in the status bar (red if it is an error). O(1)
void setStatus(string message, bool isError)
{
    statusMessage = message;
    statusIsError = isError;
}

// Saves one question and its answer for the "Your Answers" card. O(1)
void rememberAnswer(string question, bool saidYes)
{
    if (historyCount < MAX_HISTORY)
    {
        historyQuestions[historyCount] = question;
        historyAnswers[historyCount] = saidYes;
        historyCount++;
    }
}

// Draws normal text at (x, y). O(k), k = text length
void drawText(sf::RenderWindow& window, string text, float x, float y, int size, sf::Color color)
{
    sf::Text drawable;
    drawable.setFont(mainFont);
    drawable.setString(text);
    drawable.setCharacterSize(size);
    drawable.setFillColor(color);
    drawable.setPosition((int)x, (int)y);
    window.draw(drawable);
}

// Draws bold text at (x, y). O(k), k = text length
void drawBoldText(sf::RenderWindow& window, string text, float x, float y, int size, sf::Color color)
{
    sf::Text drawable;
    drawable.setFont(boldFont);
    drawable.setString(text);
    drawable.setCharacterSize(size);
    drawable.setFillColor(color);
    drawable.setPosition((int)x, (int)y);
    window.draw(drawable);
}

// Width in pixels of a text, so we can center it or put a box around it. O(k)
float textWidth(string text, int size, bool bold)
{
    sf::Text measure;
    measure.setFont(bold ? boldFont : mainFont);
    measure.setString(text);
    measure.setCharacterSize(size);
    return measure.getLocalBounds().width;
}

// Draws a filled rectangle. O(1)
void drawRectangle(sf::RenderWindow& window, float x, float y, float width, float height, sf::Color color)
{
    sf::RectangleShape rectangle(sf::Vector2f(width, height));
    rectangle.setPosition(x, y);
    rectangle.setFillColor(color);
    window.draw(rectangle);
}

// Draws a filled circle around (centerX, centerY). O(1)
void drawCircle(sf::RenderWindow& window, float centerX, float centerY, float radius, sf::Color color)
{
    sf::CircleShape circle(radius);
    circle.setPosition(centerX - radius, centerY - radius);
    circle.setFillColor(color);
    window.draw(circle);
}

// A very light version of a colour (used as background behind coloured text). O(1)
sf::Color lightColor(sf::Color color)
{
    return sf::Color(color.r + (255 - color.r) * 85 / 100,
                     color.g + (255 - color.g) * 85 / 100,
                     color.b + (255 - color.b) * 85 / 100);
}

// Draws a white card with round corners, a soft shadow and an optional title. O(1)
void drawCard(sf::RenderWindow& window, float x, float y, float width, float height, string title)
{
    drawRoundedRectangle(window, x, y + 2, width, height, 12, sf::Color(15, 23, 42, 14));   // shadow
    drawRoundedRectangle(window, x, y, width, height, 12, CARD_COLOR, BORDER_COLOR);
    if (title != "")
    {
        drawBoldText(window, title, x + 20, y + 14, 15, TEXT_COLOR);
        drawRectangle(window, x + 1, y + 44, width - 2, 1, BORDER_COLOR);
    }
}

// Draws a small rounded label like "FREE" or "CRITICAL". Returns its width. O(k)
float drawPill(sf::RenderWindow& window, string text, float x, float y, sf::Color color)
{
    float width = textWidth(text, 11, true) + 18;
    drawRoundedRectangle(window, x, y, width, 22, 11, lightColor(color));
    drawBoldText(window, text, x + 9, y + 4, 11, color);
    return width;
}

// Puts a new line every 'lineLength' characters (at a space) so long text fits. O(k)
string wrapText(string text, int lineLength)
{
    string result = "";
    int charactersInLine = 0;
    for (int i = 0; i < (int)text.length(); i++)
    {
        if (text[i] == ' ' && charactersInLine >= lineLength)
        {
            result += '\n';
            charactersInLine = 0;
        }
        else
        {
            result += text[i];
            charactersInLine++;
        }
    }
    return result;
}

// Cuts a text to maxLength characters and adds "..." if it was longer. O(k)
string shortenText(string text, int maxLength)
{
    if ((int)text.length() <= maxLength)
        return text;
    return text.substr(0, maxLength - 3) + "...";
}

// Turns a severity 1-10 into a word: MINOR, MODERATE, SERIOUS or CRITICAL. O(1)
string severityLabel(int severity)
{
    if (severity >= 9) return "CRITICAL";
    if (severity >= 7) return "SERIOUS";
    if (severity >= 4) return "MODERATE";
    return "MINOR";
}

// Colour for a severity: green, amber, orange or red. O(1)
sf::Color severityColor(int severity)
{
    if (severity >= 9) return RED;
    if (severity >= 7) return ORANGE;
    if (severity >= 4) return AMBER;
    return GREEN;
}

// Reads a whole number from a text box. Shows an error and returns false if it is not one. O(k)
bool readNumber(TextBox& box, string fieldName, int& number)
{
    if (!textToNumber(box.value, number))
    {
        setStatus(fieldName + " must be a whole number.", true);
        return false;
    }
    return true;
}

// Square root using Newton's method (so we do not need the cmath library). O(1): always 20 steps
float squareRoot(float number)
{
    if (number <= 0)
        return 0;
    float guess = number / 2 + 1;
    for (int step = 0; step < 20; step++)
        guess = (guess + number / guess) / 2;
    return guess;
}

// SFML has no thick lines, so we draw a long thin 4-corner shape from (x1,y1) to (x2,y2). O(1)
void drawThickLine(sf::RenderWindow& window, float x1, float y1, float x2, float y2,
                   float thickness, sf::Color color)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    float length = squareRoot(dx * dx + dy * dy);
    if (length == 0)
        return;

    // a small step at a right angle to the line, half the thickness long
    float sideX = -dy / length * thickness / 2;
    float sideY = dx / length * thickness / 2;

    sf::ConvexShape line;
    line.setPointCount(4);
    line.setPoint(0, sf::Vector2f(x1 + sideX, y1 + sideY));
    line.setPoint(1, sf::Vector2f(x2 + sideX, y2 + sideY));
    line.setPoint(2, sf::Vector2f(x2 - sideX, y2 - sideY));
    line.setPoint(3, sf::Vector2f(x1 - sideX, y1 - sideY));
    line.setFillColor(color);
    window.draw(line);
}

// Screen x position of a map location. O(1)
float mapX(int locationId)
{
    return MAP_X + hospitalSystem.cityMap.getX(locationId);
}

// Screen y position of a map location. O(1)
float mapY(int locationId)
{
    return MAP_Y + hospitalSystem.cityMap.getY(locationId);
}

// Writes meters as kilometers with one decimal, e.g. 2350 -> "2.3 km". O(1)
string metersToText(int meters)
{
    int tenths = meters / 100;
    return to_string(tenths / 10) + "." + to_string(tenths % 10) + " km";
}

// Colour of an ambulance: green = free, orange = going to patient, red = going to hospital. O(1)
sf::Color ambulanceColor(int status)
{
    if (status == AMBULANCE_TO_PATIENT) return ORANGE;
    if (status == AMBULANCE_TO_HOSPITAL) return RED;
    return GREEN;
}

// Short text and colour for a patient's status (used in tables). O(1)
string patientStatusLabel(int status)
{
    if (status == STATUS_WAITING) return "WAITING";
    if (status == STATUS_AMBULANCE_SENT) return "AMBULANCE SENT";
    if (status == STATUS_TO_HOSPITAL) return "TO HOSPITAL";
    return "AT HOSPITAL";
}

// Colour that goes with patientStatusLabel(). O(1)
sf::Color patientStatusColor(int status)
{
    if (status == STATUS_WAITING) return AMBER;
    if (status == STATUS_AMBULANCE_SENT) return ORANGE;
    if (status == STATUS_TO_HOSPITAL) return BLUE;
    return GREEN;
}

// Fills priorityOrder[] from the AVL tree and returns how many patients are waiting. O(n)
int loadWaitingOrder()
{
    return hospitalSystem.waitingPatients.getPatientsInPriorityOrder(priorityOrder, MAX_PATIENTS);
}

// Clears the list of answers shown on the assessment screen. O(1)
void resetAssessment()
{
    questionsAnswered = 0;
    historyCount = 0;
}

// ---------------------------------------------------------------- setup

// Places every button and text box on the screens. O(1)
void setupWidgets()
{
    // side menu
    callsTabButton.setup("", 12, 122, 176, 40, boldFont, SIDEBAR_COLOR);
    assessTabButton.setup("", 12, 170, 176, 40, boldFont, SIDEBAR_COLOR);
    dispatchTabButton.setup("", 12, 218, 176, 40, boldFont, SIDEBAR_COLOR);
    recordsTabButton.setup("", 12, 266, 176, 40, boldFont, SIDEBAR_COLOR);
    saveButton.setup("Save All Data", 12, 596, 176, 40, boldFont, GREEN);

    // call center: card "New Emergency Call"
    nameBox.setup("Patient name", FORM_X, 140, 280, mainFont, 25, false);
    ageBox.setup("Age", FORM_X, 200, 80, mainFont, 3, true);
    addressBox.setup("House / street address", FORM_X, 260, 280, mainFont, 30, false);
    addCallButton.setup("Add Call to Line", FORM_X, 328, 280, 40, boldFont, BLUE);
    previousAreaButton.setup("<", FORM_X + 96, 218, 28, 34, boldFont, BLUE);
    nextAreaButton.setup(">", FORM_X + 252, 218, 28, 34, boldFont, BLUE);
    previousAreaButton.outlined = true;
    nextAreaButton.outlined = true;
    nameBox.placeholder = "e.g. Sara Ahmed";
    ageBox.placeholder = "Years";
    addressBox.placeholder = "e.g. House 12, Street 5";

    // call center: button in the header of the queue card
    answerCallButton.setup("Answer Next Call", LEFT_X + LEFT_WIDTH - 20 - 140, 400 + 8, 140, 30, boldFont, GREEN);

    // assessment
    yesButton.setup("YES", 252, 440, 252, 64, boldFont, GREEN);
    noButton.setup("NO", 520, 440, 252, 64, boldFont, RED);
    dispatchButton.setup("Save Patient & Dispatch Ambulance", 252, 440, 520, 64, boldFont, RED);
    restartButton.setup("Ask Questions Again", 252, 560, 520, 40, boldFont, GREY);
    restartButton.outlined = true;
    emptyAnswerButton.setup("Answer Next Call", 252, 300, 240, 44, boldFont, GREEN);

    // live dispatch: button in the header of the waiting list card
    dispatchNowButton.setup("Dispatch Now", LEFT_X + LEFT_WIDTH - 20 - 112, CONTENT_TOP + 8, 112, 28, boldFont, RED);

    // patient records: search card and details card
    patientIdBox.setup("Patient ID", FORM_X, 140, 180, mainFont, 6, true);
    searchButton.setup("Search", FORM_X + 192, 158, 88, 34, boldFont, BLUE);
    newSeverityBox.setup("New severity", FORM_X, 508, 100, mainFont, 2, true);
    updateButton.setup("Update", FORM_X + 112, 526, 80, 34, boldFont, ORANGE);
    deleteButton.setup("Delete", FORM_X + 200, 526, 80, 34, boldFont, RED);
    deleteButton.outlined = true;
    patientIdBox.placeholder = "e.g. 3";
    newSeverityBox.placeholder = "1 - 10";

    // patient records: page buttons under the table
    previousPageButton.setup("< Newer", RIGHT_X + RIGHT_WIDTH - 20 - 196, CONTENT_BOTTOM - 48, 92, 32, boldFont, BLUE);
    nextPageButton.setup("Older >", RIGHT_X + RIGHT_WIDTH - 20 - 92, CONTENT_BOTTOM - 48, 92, 32, boldFont, BLUE);
    previousPageButton.outlined = true;
    nextPageButton.outlined = true;
}

// ---------------------------------------------------------------- drawing: parts on every screen

// Draws one menu item in the sidebar (blue when its screen is open). O(1)
void drawTab(sf::RenderWindow& window, Button& tab, string number, string text, bool isOpen)
{
    tab.color = isOpen ? BLUE : SIDEBAR_COLOR;
    tab.draw(window, mouseX, mouseY);

    float x = tab.box.getPosition().x;
    float y = tab.box.getPosition().y;
    drawCircle(window, x + 22, y + 20, 11, isOpen ? sf::Color(255, 255, 255, 50) : SIDEBAR_LIGHT_COLOR);
    drawBoldText(window, number, x + 22 - textWidth(number, 12, true) / 2 - 1, y + 12, 12, sf::Color::White);
    drawBoldText(window, text, x + 44, y + 11, 14, isOpen ? sf::Color::White : sf::Color(203, 213, 225));
}

// Draws the dark sidebar: logo, menu, live numbers and save button. O(1)
void drawSideMenu(sf::RenderWindow& window)
{
    drawRectangle(window, 0, 0, SIDEBAR_WIDTH, WINDOW_HEIGHT, SIDEBAR_COLOR);

    // logo: white cross on a red rounded square
    drawRoundedRectangle(window, 16, 14, 40, 40, 10, RED);
    drawRectangle(window, 32, 22, 8, 24, sf::Color::White);
    drawRectangle(window, 24, 30, 24, 8, sf::Color::White);
    drawBoldText(window, "Rescue Desk", 68, 14, 17, sf::Color::White);
    drawText(window, "Islamabad Dispatch", 68, 37, 12, sf::Color(148, 163, 184));
    drawRectangle(window, 16, 72, 168, 1, SIDEBAR_LIGHT_COLOR);

    drawBoldText(window, "ONE EMERGENCY, STEP BY STEP", 20, 96, 10, sf::Color(100, 116, 139));
    drawTab(window, callsTabButton, "1", "Call Center", currentScreen == SCREEN_CALLS);
    drawTab(window, assessTabButton, "2", "Assessment", currentScreen == SCREEN_ASSESS);
    drawTab(window, dispatchTabButton, "3", "Live Dispatch", currentScreen == SCREEN_DISPATCH);
    drawTab(window, recordsTabButton, "4", "Patient Records", currentScreen == SCREEN_RECORDS);

    // quick numbers about the whole system
    drawBoldText(window, "LIVE OVERVIEW", 20, 330, 10, sf::Color(100, 116, 139));
    string labels[4] = { "Callers in line", "Need ambulance", "Free ambulances", "Patient records" };
    string values[4] = { to_string(hospitalSystem.incomingCalls.getSize()),
                         to_string(hospitalSystem.waitingPatients.getSize()),
                         to_string(hospitalSystem.countFreeAmbulances()) + "/" + to_string(hospitalSystem.ambulanceCount),
                         to_string(hospitalSystem.patientTable.getCount()) };
    sf::Color dots[4] = { BLUE, RED, GREEN, PURPLE };
    for (int i = 0; i < 4; i++)
    {
        float y = 352 + i * 46;
        drawRoundedRectangle(window, 12, y, 176, 38, 8, SIDEBAR_LIGHT_COLOR);
        drawCircle(window, 26, y + 19, 4, dots[i]);
        drawText(window, labels[i], 38, y + 12, 12, sf::Color(203, 213, 225));
        drawBoldText(window, values[i], 176 - textWidth(values[i], 15, true), y + 9, 15, sf::Color::White);
    }

    drawCircle(window, 24, 576, 4, GREEN);
    drawText(window, "Auto-save is on", 36, 568, 12, sf::Color(148, 163, 184));
    saveButton.draw(window, mouseX, mouseY);
    drawText(window, "CS 216L  |  Data Structures Lab", 20, 662, 11, sf::Color(100, 116, 139));
}

// Draws the white bar at the top with the screen title. O(1)
void drawHeader(sf::RenderWindow& window, string title, string subtitle)
{
    drawRectangle(window, SIDEBAR_WIDTH, 0, WINDOW_WIDTH - SIDEBAR_WIDTH, HEADER_HEIGHT, CARD_COLOR);
    drawRectangle(window, SIDEBAR_WIDTH, HEADER_HEIGHT, WINDOW_WIDTH - SIDEBAR_WIDTH, 1, BORDER_COLOR);
    drawBoldText(window, title, LEFT_X, 10, 21, TEXT_COLOR);
    drawText(window, subtitle, LEFT_X, 38, 13, MUTED_TEXT_COLOR);

    // small chip on the right: how many ambulances are on the road
    int busy = hospitalSystem.ambulanceCount - hospitalSystem.countFreeAmbulances();
    string chipText = to_string(busy) + " ambulance" + (busy == 1 ? "" : "s") + " on the road";
    sf::Color chipColor = busy > 0 ? ORANGE : GREEN;
    float chipWidth = textWidth(chipText, 12, true) + 40;
    float chipX = WINDOW_WIDTH - 24 - chipWidth;
    drawRoundedRectangle(window, chipX, 18, chipWidth, 28, 14, lightColor(chipColor));
    drawCircle(window, chipX + 16, 32, 4, chipColor);
    drawBoldText(window, chipText, chipX + 28, 24, 12, chipColor);
}

// Draws the bar at the bottom with the last message. O(k)
void drawStatusBar(sf::RenderWindow& window)
{
    sf::Color color = statusIsError ? RED : GREEN;
    drawRectangle(window, SIDEBAR_WIDTH, STATUS_BAR_TOP, WINDOW_WIDTH - SIDEBAR_WIDTH, 40, CARD_COLOR);
    drawRectangle(window, SIDEBAR_WIDTH, STATUS_BAR_TOP, WINDOW_WIDTH - SIDEBAR_WIDTH, 1, BORDER_COLOR);
    drawCircle(window, LEFT_X + 6, STATUS_BAR_TOP + 20, 9, lightColor(color));
    drawCircle(window, LEFT_X + 6, STATUS_BAR_TOP + 20, 4, color);
    drawText(window, shortenText(statusMessage, 130), LEFT_X + 24, STATUS_BAR_TOP + 11, 13,
             statusIsError ? RED : TEXT_COLOR);
}

// Draws a small "label: value" line used in the detail cards. O(k)
void drawDetail(sf::RenderWindow& window, string label, string value, float x, float y, float valueX)
{
    drawText(window, label, x, y, 13, MUTED_TEXT_COLOR);
    drawBoldText(window, value, valueX, y, 13, TEXT_COLOR);
}

// ---------------------------------------------------------------- drawing: the Islamabad map

// Draws the real map of Islamabad with roads, hospitals, waiting patients and moving ambulances.
// 'clickHint' is true on the call center screen, where the user picks the caller's area. O(V + E + a + n)
void drawMap(sf::RenderWindow& window, string title, string subtitle, bool clickHint)
{
    CityGraph& map = hospitalSystem.cityMap;
    drawCard(window, RIGHT_X, CONTENT_TOP, RIGHT_WIDTH, CONTENT_BOTTOM - CONTENT_TOP, title);
    drawText(window, subtitle, RIGHT_X + 20 + textWidth(title, 15, true) + 10, CONTENT_TOP + 17, 12, MUTED_TEXT_COLOR);

    // the map picture, made a little lighter so our drawings stand out
    if (mapPictureLoaded)
    {
        sf::Sprite mapPicture(mapTexture);
        mapPicture.setPosition(MAP_X, MAP_Y);
        window.draw(mapPicture);
        drawRectangle(window, MAP_X, MAP_Y, MAP_WIDTH, MAP_HEIGHT, sf::Color(255, 255, 255, 80));
    }
    else
    {
        drawRectangle(window, MAP_X, MAP_Y, MAP_WIDTH, MAP_HEIGHT, sf::Color(248, 250, 252));
    }

    // roads of our graph (each road is stored twice, so draw it only when from < to)
    for (int from = 0; from < map.getLocationCount(); from++)
    {
        for (Edge* road = map.getFirstEdge(from); road != nullptr; road = road->next)
        {
            if (from < road->toLocation)
                drawThickLine(window, mapX(from), mapY(from), mapX(road->toLocation), mapY(road->toLocation),
                              3, sf::Color(30, 64, 175, 110));
        }
    }

    // routes of the ambulances that are on a trip (only the part still to drive)
    for (int i = 0; i < hospitalSystem.ambulanceCount; i++)
    {
        Ambulance& ambulance = hospitalSystem.ambulances[i];
        if (ambulance.status == AMBULANCE_FREE)
            continue;
        sf::Color color = ambulanceColor(ambulance.status);
        float lastX, lastY;
        hospitalSystem.getAmbulancePosition(i, lastX, lastY);
        lastX += MAP_X;
        lastY += MAP_Y;

        // find the road the ambulance is on now, then draw from there to the hospital
        float metersLeft = ambulance.metersDriven;
        for (int k = 0; k + 1 < ambulance.routeLength; k++)
        {
            int roadLength = map.getRoadDistance(ambulance.route[k], ambulance.route[k + 1]);
            if (metersLeft >= roadLength)
            {
                metersLeft -= roadLength;     // this road is already driven
                continue;
            }
            int next = ambulance.route[k + 1];
            drawThickLine(window, lastX, lastY, mapX(next), mapY(next), 12, sf::Color(color.r, color.g, color.b, 60));
            drawThickLine(window, lastX, lastY, mapX(next), mapY(next), 5, color);
            lastX = mapX(next);
            lastY = mapY(next);
            metersLeft = 0;
        }
    }

    // places (blue dots) and hospitals (red crosses); names are drawn afterwards so they stay on top
    for (int i = 0; i < map.getLocationCount(); i++)
    {
        float x = mapX(i);
        float y = mapY(i);
        if (map.isHospital(i))
        {
            drawRoundedRectangle(window, x - 9, y - 9, 18, 18, 5, RED, sf::Color::White);
            drawRectangle(window, x - 2, y - 6, 4, 12, sf::Color::White);
            drawRectangle(window, x - 6, y - 2, 12, 4, sf::Color::White);
        }
        else
        {
            bool isSelected = clickHint && i == selectedLocation;
            if (isSelected)
                drawCircle(window, x, y, 14, sf::Color(37, 99, 235, 70));
            drawCircle(window, x, y, 6, sf::Color::White);
            drawCircle(window, x, y, 4, isSelected ? GREEN : BLUE);
        }
    }
    for (int i = 0; i < map.getLocationCount(); i++)
    {
        float x = mapX(i);
        float y = mapY(i);
        string name = map.getName(i);
        if (map.isHospital(i))
        {
            // short name ("PIMS Hospital" -> "PIMS"), to the right of the cross (below it near the right edge)
            int cut = name.find(" Hospital");
            if (cut > 0)
                name = name.substr(0, cut);
            float width = textWidth(name, 11, true);
            float labelX = x + 12;
            float labelY = y - 8;
            if (x > MAP_X + 500)
            {
                labelX = x - width / 2;
                labelY = y + 11;
            }
            drawRoundedRectangle(window, labelX - 4, labelY, width + 8, 16, 5, sf::Color(255, 255, 255, 235));
            drawBoldText(window, name, labelX, labelY, 11, RED);
        }
        else
        {
            float width = textWidth(name, 10, false);
            drawRoundedRectangle(window, x - width / 2 - 3, y + 7, width + 6, 14, 4, sf::Color(255, 255, 255, 215));
            drawText(window, name, x - width / 2, y + 7, 10, TEXT_COLOR);
        }
    }

    // patients that still need to be picked up: a red marker with the severity number
    bool markerDrawn[MAX_LOCATIONS];
    for (int i = 0; i < MAX_LOCATIONS; i++)
        markerDrawn[i] = false;
    int waitingCount = loadWaitingOrder();
    for (int i = 0; i < waitingCount + hospitalSystem.ambulanceCount; i++)
    {
        Patient* patient = nullptr;
        if (i < waitingCount)
            patient = hospitalSystem.findPatient(priorityOrder[i]);     // waiting, most critical first
        else if (hospitalSystem.ambulances[i - waitingCount].status == AMBULANCE_TO_PATIENT)
            patient = hospitalSystem.findPatient(hospitalSystem.ambulances[i - waitingCount].patientId);
        if (patient == nullptr || markerDrawn[patient->locationId])
            continue;
        markerDrawn[patient->locationId] = true;

        float x = mapX(patient->locationId) + 12;
        float y = mapY(patient->locationId) - 30;
        sf::Color color = severityColor(patient->severity);
        drawRectangle(window, x - 1, y + 10, 2, 16, color);       // the pin's stick
        drawCircle(window, x, y + 10, 11, sf::Color::White);
        drawCircle(window, x, y + 10, 9, color);
        string number = to_string(patient->severity);
        drawBoldText(window, number, x - textWidth(number, 11, true) / 2 - 1, y + 2, 11, sf::Color::White);
    }

    // ambulances (moving badges)
    for (int i = 0; i < hospitalSystem.ambulanceCount; i++)
    {
        float x, y;
        hospitalSystem.getAmbulancePosition(i, x, y);
        x += MAP_X - 16;
        y += MAP_Y - 34 + (i % 2) * 2;
        sf::Color color = ambulanceColor(hospitalSystem.ambulances[i].status);
        drawRoundedRectangle(window, x, y, 32, 20, 6, color, sf::Color::White);
        drawRectangle(window, x + 14, y + 19, 4, 6, color);    // small pointer under the badge
        drawBoldText(window, "A" + to_string(hospitalSystem.ambulances[i].id), x + 7, y + 3, 11, sf::Color::White);
    }

    // credit for the map picture (required by OpenStreetMap)
    string credit = "Map data: OpenStreetMap contributors";
    float creditWidth = textWidth(credit, 10, false);
    drawRectangle(window, MAP_X + MAP_WIDTH - creditWidth - 10, MAP_Y + MAP_HEIGHT - 16, creditWidth + 10, 16, sf::Color(255, 255, 255, 220));
    drawText(window, credit, MAP_X + MAP_WIDTH - creditWidth - 5, MAP_Y + MAP_HEIGHT - 15, 10, MUTED_TEXT_COLOR);

    // legend under the map
    float legendY = MAP_Y + MAP_HEIGHT + 10;
    float x = RIGHT_X + 20;
    if (clickHint)
    {
        drawCircle(window, x + 6, legendY + 7, 6, BLUE);
        drawBoldText(window, "Click a blue dot to choose the caller's area", x + 18, legendY, 12, BLUE);
    }
    else
    {
        drawRoundedRectangle(window, x, legendY + 1, 18, 12, 3, GREEN);
        drawText(window, "Free", x + 24, legendY, 12, MUTED_TEXT_COLOR);
        x += 62;
        drawRoundedRectangle(window, x, legendY + 1, 18, 12, 3, ORANGE);
        drawText(window, "To patient", x + 24, legendY, 12, MUTED_TEXT_COLOR);
        x += 96;
        drawRoundedRectangle(window, x, legendY + 1, 18, 12, 3, RED);
        drawText(window, "To hospital", x + 24, legendY, 12, MUTED_TEXT_COLOR);
        x += 100;
        drawCircle(window, x + 7, legendY + 7, 7, RED);
        drawText(window, "Patient (severity)", x + 20, legendY, 12, MUTED_TEXT_COLOR);
    }
    if (clickHint)
        drawText(window, "Roads: Graph  |  Routes: Dijkstra", RIGHT_X + RIGHT_WIDTH - 20 - textWidth("Roads: Graph  |  Routes: Dijkstra", 12, false), legendY, 12, MUTED_TEXT_COLOR);
}

// ---------------------------------------------------------------- screen 1: call center

// Draws the new call form, the queue of callers and the map to pick the area. O(c + V + E)
void drawCallsScreen(sf::RenderWindow& window)
{
    drawHeader(window, "Call Center", "Take the caller's details and address. Calls wait in line until answered  -  Queue (FIFO)");

    // ---- card: new call form
    drawCard(window, LEFT_X, CONTENT_TOP, LEFT_WIDTH, 300, "New Emergency Call");
    nameBox.draw(window);
    ageBox.draw(window);
    addressBox.draw(window);

    // area (sector) chosen on the map, shown like a read-only box
    float areaX = FORM_X + 96;
    drawText(window, "Area (use < > or click the map)", areaX, 200, 12, sf::Color(71, 85, 105));
    if (selectedLocation >= 0)
    {
        drawRoundedRectangle(window, areaX + 32, 218, 120, 34, 8, lightColor(GREEN), GREEN);
        string areaName = hospitalSystem.cityMap.getName(selectedLocation);
        drawBoldText(window, areaName, areaX + 92 - textWidth(areaName, 14, true) / 2, 226, 14, TEXT_COLOR);
    }
    else
    {
        drawRoundedRectangle(window, areaX + 32, 218, 120, 34, 8, BACKGROUND_COLOR, BORDER_COLOR);
        drawText(window, "Not chosen", areaX + 92 - textWidth("Not chosen", 14, false) / 2, 226, 14, sf::Color(148, 163, 184));
    }
    previousAreaButton.draw(window, mouseX, mouseY);
    nextAreaButton.draw(window, mouseX, mouseY);
    addCallButton.draw(window, mouseX, mouseY);

    // ---- card: callers waiting in the queue (front first)
    float queueTop = 400;
    drawCard(window, LEFT_X, queueTop, LEFT_WIDTH, CONTENT_BOTTOM - queueTop, "Callers in Line");
    answerCallButton.draw(window, mouseX, mouseY);

    int callCount = hospitalSystem.incomingCalls.getSize();
    EmergencyCall calls[4];
    int shown = hospitalSystem.incomingCalls.copyToArray(calls, 4);
    if (callCount == 0)
        drawText(window, "No callers waiting. Add a call above.", LEFT_X + 20, queueTop + 64, 13, MUTED_TEXT_COLOR);
    for (int i = 0; i < shown; i++)
    {
        float rowY = queueTop + 56 + i * 42;
        if (i == 0)
            drawRoundedRectangle(window, LEFT_X + 10, rowY - 4, LEFT_WIDTH - 20, 40, 8, lightColor(GREEN));
        drawCircle(window, LEFT_X + 32, rowY + 16, 12, i == 0 ? GREEN : BACKGROUND_COLOR);
        drawBoldText(window, to_string(i + 1), LEFT_X + 32 - textWidth(to_string(i + 1), 11, true) / 2 - 1, rowY + 8, 11,
                     i == 0 ? sf::Color::White : MUTED_TEXT_COLOR);
        drawBoldText(window, shortenText(calls[i].callerName, 20), LEFT_X + 54, rowY + 1, 13, TEXT_COLOR);
        drawText(window, shortenText(calls[i].address, 18) + ", " + hospitalSystem.cityMap.getName(calls[i].locationId),
                 LEFT_X + 54, rowY + 17, 11, MUTED_TEXT_COLOR);
        drawText(window, "#" + to_string(calls[i].callId), LEFT_X + LEFT_WIDTH - 50, rowY + 8, 12, MUTED_TEXT_COLOR);
    }
    if (callCount > shown)
        drawText(window, "+ " + to_string(callCount - shown) + " more in line", LEFT_X + 54, queueTop + 56 + shown * 42, 12, MUTED_TEXT_COLOR);

    // ---- map
    drawMap(window, "Islamabad", "Where is the caller?", true);
}

// ---------------------------------------------------------------- screen 2: assessment

// Draws the decision tree question or result for the call being answered. O(n) for counting tree nodes
void drawAssessScreen(sf::RenderWindow& window)
{
    DecisionTree& tree = hospitalSystem.decisionTree;
    drawHeader(window, "Assessment", "Ask yes / no questions to find out how serious it is  -  Binary Decision Tree");

    float cardX = LEFT_X;
    float cardWidth = 576;
    float innerX = cardX + 28;
    drawCard(window, cardX, CONTENT_TOP, cardWidth, CONTENT_BOTTOM - CONTENT_TOP, "");

    float sideX = cardX + cardWidth + GAP;
    float sideWidth = 1176 - sideX;

    // ---- nobody on the line: show how to start
    if (!hospitalSystem.hasCurrentCall)
    {
        drawPill(window, "NO ACTIVE CALL", innerX, CONTENT_TOP + 28, GREY);
        drawBoldText(window, "Answer a call to start\nthe assessment", innerX, CONTENT_TOP + 70, 28, TEXT_COLOR);
        int callCount = hospitalSystem.incomingCalls.getSize();
        drawText(window, to_string(callCount) + " caller(s) waiting in line.", innerX, CONTENT_TOP + 160, 14, MUTED_TEXT_COLOR);
        emptyAnswerButton.draw(window, mouseX, mouseY);

        drawCard(window, sideX, CONTENT_TOP, sideWidth, CONTENT_BOTTOM - CONTENT_TOP, "How it works");
        string steps[5] = { "Caller is added to the line (Queue)",
                            "Operator answers the first caller",
                            "Yes/No questions give a severity",
                            "Severity 7-10: ambulance at once.\n1-6: waiting list, most severe first (AVL)",
                            "Shortest route on the map\n(Graph + Dijkstra)" };
        for (int i = 0; i < 5; i++)
        {
            float rowY = CONTENT_TOP + 64 + i * 62;
            drawCircle(window, sideX + 34, rowY + 12, 13, lightColor(BLUE));
            drawBoldText(window, to_string(i + 1), sideX + 34 - textWidth(to_string(i + 1), 12, true) / 2 - 1, rowY + 4, 12, BLUE);
            drawText(window, steps[i], sideX + 58, rowY + 2, 13, TEXT_COLOR);
        }
        return;
    }

    // ---- left card: the current question or the result
    if (!tree.isFinished())
    {
        drawPill(window, "QUESTION " + to_string(questionsAnswered + 1), innerX, CONTENT_TOP + 28, BLUE);
        drawBoldText(window, wrapText(tree.getCurrentText(), 24), innerX, CONTENT_TOP + 70, 28, TEXT_COLOR);
        drawText(window, "Ask the caller, then choose YES or NO.", innerX, CONTENT_TOP + 224, 14, MUTED_TEXT_COLOR);

        // progress bar: how far down the tree we are
        int maxQuestions = tree.getHeight() - 1;
        float barWidth = cardWidth - 56;
        drawText(window, "Progress", innerX, CONTENT_TOP + 290, 12, MUTED_TEXT_COLOR);
        string stepText = "Step " + to_string(questionsAnswered + 1) + " of up to " + to_string(maxQuestions);
        drawText(window, stepText, innerX + barWidth - textWidth(stepText, 12, false), CONTENT_TOP + 290, 12, MUTED_TEXT_COLOR);
        drawRoundedRectangle(window, innerX, CONTENT_TOP + 314, barWidth, 8, 4, BORDER_COLOR);
        if (maxQuestions > 0)
            drawRoundedRectangle(window, innerX, CONTENT_TOP + 314, barWidth * (questionsAnswered + 1) / maxQuestions, 8, 4, BLUE);

        yesButton.draw(window, mouseX, mouseY);
        noButton.draw(window, mouseX, mouseY);
    }
    else
    {
        int severity = tree.getCurrentSeverity();
        sf::Color color = severityColor(severity);
        drawPill(window, "RESULT AFTER " + to_string(questionsAnswered) + " QUESTIONS", innerX, CONTENT_TOP + 28, color);
        drawText(window, wrapText(tree.getCurrentText(), 38), innerX, CONTENT_TOP + 70, 22, TEXT_COLOR);

        drawText(window, "Severity", innerX, CONTENT_TOP + 180, 13, MUTED_TEXT_COLOR);
        string severityText = to_string(severity);
        drawBoldText(window, severityText, innerX, CONTENT_TOP + 196, 56, color);
        float afterNumber = innerX + textWidth(severityText, 56, true) + 10;
        drawBoldText(window, "/ 10", afterNumber, CONTENT_TOP + 232, 18, MUTED_TEXT_COLOR);
        drawPill(window, severityLabel(severity), afterNumber + 50, CONTENT_TOP + 232, color);

        // severity meter: 10 bars
        for (int i = 1; i <= 10; i++)
            drawRoundedRectangle(window, innerX + (i - 1) * 52, CONTENT_TOP + 300, 48, 10, 5,
                                 i <= severity ? color : BORDER_COLOR);
        drawText(window, "Higher severity = this patient gets the next free ambulance first.",
                 innerX, CONTENT_TOP + 322, 12, MUTED_TEXT_COLOR);

        // the button says what will happen next
        if (severity >= URGENT_SEVERITY)
        {
            dispatchButton.setup("Save Patient & Send Ambulance Now", 252, 440, 520, 64, boldFont, RED);
            drawText(window, "Severity above 6 is URGENT: the nearest free ambulance is sent at once.",
                     innerX, CONTENT_TOP + 428, 12, MUTED_TEXT_COLOR);
            drawText(window, "If all ambulances are busy, this patient is first for the next free one.", innerX, CONTENT_TOP + 444, 12, MUTED_TEXT_COLOR);
        }
        else
        {
            dispatchButton.setup("Save Patient & Add to Waiting List", 252, 440, 520, 64, boldFont, AMBER);
            drawText(window, "Severity 6 or less is not urgent: the patient joins the waiting list. When more than " +
                     to_string(WAITING_LIST_LIMIT) + " wait,", innerX, CONTENT_TOP + 428, 12, MUTED_TEXT_COLOR);
            drawText(window, "they are compared by severity and the most severe get ambulances first.", innerX, CONTENT_TOP + 444, 12, MUTED_TEXT_COLOR);
        }
        dispatchButton.draw(window, mouseX, mouseY);
    }
    restartButton.draw(window, mouseX, mouseY);
    drawText(window, "Student project for learning data structures. Not real medical advice.",
             innerX, CONTENT_BOTTOM - 30, 11, sf::Color(148, 163, 184));

    // ---- right column, top: who is on the phone
    EmergencyCall& call = hospitalSystem.currentCall;
    drawCard(window, sideX, CONTENT_TOP, sideWidth, 196, "On the Line  -  Call #" + to_string(call.callId));
    float valueX = sideX + 96;
    drawDetail(window, "Name", shortenText(call.callerName, 26), sideX + 20, CONTENT_TOP + 62, valueX);
    drawDetail(window, "Age", to_string(call.age) + " years", sideX + 20, CONTENT_TOP + 90, valueX);
    drawDetail(window, "Address", shortenText(call.address, 26), sideX + 20, CONTENT_TOP + 118, valueX);
    drawDetail(window, "Area", hospitalSystem.cityMap.getName(call.locationId) + ", Islamabad", sideX + 20, CONTENT_TOP + 146, valueX);

    // ---- right column, bottom: the answers given so far
    float answersTop = CONTENT_TOP + 196 + GAP;
    drawCard(window, sideX, answersTop, sideWidth, CONTENT_BOTTOM - answersTop, "Answers");
    if (historyCount == 0)
        drawText(window, "No answers yet. The path through\nthe decision tree will appear here.", sideX + 20, answersTop + 64, 13, MUTED_TEXT_COLOR);
    for (int i = 0; i < historyCount && i < 7; i++)
    {
        float rowY = answersTop + 58 + i * 38;
        drawCircle(window, sideX + 32, rowY + 11, 11, BACKGROUND_COLOR);
        drawBoldText(window, to_string(i + 1), sideX + 32 - textWidth(to_string(i + 1), 11, true) / 2 - 1, rowY + 3, 11, MUTED_TEXT_COLOR);
        drawText(window, shortenText(historyQuestions[i], 34), sideX + 52, rowY + 3, 13, TEXT_COLOR);
        if (historyAnswers[i])
            drawPill(window, "YES", sideX + sideWidth - 64, rowY, GREEN);
        else
            drawPill(window, "NO", sideX + sideWidth - 64, rowY, RED);
    }
}

// ---------------------------------------------------------------- screen 3: live dispatch

// Draws the waiting list (AVL order), the ambulances and the live map. O(n + a + V + E)
void drawDispatchScreen(sf::RenderWindow& window)
{
    drawHeader(window, "Live Dispatch", "Most critical patient gets the nearest free ambulance, shortest route to the nearest hospital");

    // ---- card: patients waiting for an ambulance, most critical first
    float listHeight = 246;
    drawCard(window, LEFT_X, CONTENT_TOP, LEFT_WIDTH, listHeight, "Waiting List");
    dispatchNowButton.draw(window, mouseX, mouseY);
    int waitingCount = loadWaitingOrder();
    if (waitingCount == 0)
        drawText(window, "Nobody is waiting. Every patient\nhas an ambulance.", LEFT_X + 20, CONTENT_TOP + 64, 13, MUTED_TEXT_COLOR);
    if (waitingCount > 0 && waitingCount <= WAITING_LIST_LIMIT)
    {
        // low-priority patients are sent only when more than WAITING_LIST_LIMIT are waiting
        drawRoundedRectangle(window, LEFT_X + 10, CONTENT_TOP + listHeight - 40, LEFT_WIDTH - 20, 30, 8, lightColor(AMBER));
        drawBoldText(window, to_string(waitingCount) + " waiting. Next round starts at " + to_string(WAITING_LIST_LIMIT + 1) + " patients",
                     LEFT_X + 22, CONTENT_TOP + listHeight - 33, 12, AMBER);
    }
    for (int i = 0; i < waitingCount && i < 3; i++)
    {
        Patient* patient = hospitalSystem.findPatient(priorityOrder[i]);
        if (patient == nullptr)
            continue;
        float rowY = CONTENT_TOP + 56 + i * 42;
        sf::Color color = severityColor(patient->severity);
        drawCircle(window, LEFT_X + 32, rowY + 16, 13, color);
        string number = to_string(patient->severity);
        drawBoldText(window, number, LEFT_X + 32 - textWidth(number, 12, true) / 2 - 1, rowY + 8, 12, sf::Color::White);
        drawBoldText(window, shortenText(patient->name, 20), LEFT_X + 56, rowY + 1, 13, TEXT_COLOR);
        drawText(window, hospitalSystem.cityMap.getName(patient->locationId) + "  |  ID " + to_string(patient->id),
                 LEFT_X + 56, rowY + 17, 11, MUTED_TEXT_COLOR);
        drawPill(window, i == 0 ? "NEXT" : "#" + to_string(i + 1), LEFT_X + LEFT_WIDTH - 66, rowY + 5, i == 0 ? RED : GREY);
    }
    if (waitingCount > 3)
        drawText(window, "+ " + to_string(waitingCount - 3) + " more waiting", LEFT_X + 56, CONTENT_TOP + 56 + 3 * 42, 12, MUTED_TEXT_COLOR);

    // ---- card: ambulances
    float ambulanceTop = CONTENT_TOP + listHeight + GAP;
    drawCard(window, LEFT_X, ambulanceTop, LEFT_WIDTH, CONTENT_BOTTOM - ambulanceTop, "Ambulances");
    for (int i = 0; i < hospitalSystem.ambulanceCount && i < 4; i++)
    {
        Ambulance& ambulance = hospitalSystem.ambulances[i];
        float rowY = ambulanceTop + 56 + i * 58;
        sf::Color color = ambulanceColor(ambulance.status);
        drawRoundedRectangle(window, LEFT_X + 20, rowY, 34, 22, 6, color);
        drawBoldText(window, "A" + to_string(ambulance.id), LEFT_X + 28, rowY + 4, 11, sf::Color::White);

        if (ambulance.status == AMBULANCE_FREE)
        {
            drawBoldText(window, "Free", LEFT_X + 66, rowY + 2, 13, GREEN);
            drawText(window, "Parked at " + hospitalSystem.cityMap.getName(ambulance.locationId), LEFT_X + 66, rowY + 20, 12, MUTED_TEXT_COLOR);
            continue;
        }
        Patient* patient = hospitalSystem.findPatient(ambulance.patientId);
        string patientName = (patient != nullptr) ? patient->name : "patient";
        string line = (ambulance.status == AMBULANCE_TO_PATIENT) ? "Going to " + patientName
                                                                : "Taking " + patientName + " to hospital";
        drawBoldText(window, shortenText(line, 32), LEFT_X + 66, rowY + 2, 13, TEXT_COLOR);

        // progress bar of the whole trip, with a mark where the patient is picked up
        int metersLeft = ambulance.totalMeters - (int)ambulance.metersDriven;
        if (metersLeft < 0)
            metersLeft = 0;
        float barX = LEFT_X + 66;
        float barWidth = LEFT_WIDTH - 66 - 90;
        float done = 1;
        if (ambulance.totalMeters > 0)
            done = ambulance.metersDriven / ambulance.totalMeters;
        if (done > 1)
            done = 1;
        drawRoundedRectangle(window, barX, rowY + 26, barWidth, 6, 3, BORDER_COLOR);
        drawRoundedRectangle(window, barX, rowY + 26, barWidth * done, 6, 3, color);
        if (ambulance.totalMeters > 0)
            drawRectangle(window, barX + barWidth * ambulance.metersToPatient / ambulance.totalMeters - 1, rowY + 23, 2, 12, TEXT_COLOR);
        drawText(window, metersToText(metersLeft) + " left", barX + barWidth + 10, rowY + 20, 12, MUTED_TEXT_COLOR);
        drawText(window, "to " + hospitalSystem.cityMap.getName(ambulance.hospitalId), barX, rowY + 36, 11, MUTED_TEXT_COLOR);
    }

    // ---- live map
    drawMap(window, "Live Map", "Ambulances move along their shortest route", false);
}

// ---------------------------------------------------------------- screen 4: patient records

// Draws the search card, the selected patient's details and the table of all patients. O(n)
void drawRecordsScreen(sf::RenderWindow& window)
{
    drawHeader(window, "Patient Records", "Every patient ever registered, found by ID in O(1)  -  Hash Table");

    // ---- card: search
    drawCard(window, LEFT_X, CONTENT_TOP, LEFT_WIDTH, 136, "Find Patient");
    patientIdBox.draw(window);
    searchButton.draw(window, mouseX, mouseY);

    // ---- card: details of the searched patient + update / delete
    float detailTop = CONTENT_TOP + 136 + GAP;
    drawCard(window, LEFT_X, detailTop, LEFT_WIDTH, CONTENT_BOTTOM - detailTop, "Patient Details");
    Patient* patient = hospitalSystem.findPatient(searchedPatientId);
    if (patient == nullptr)
    {
        drawText(window, "Search for an ID, or click a row\nin the table.", LEFT_X + 20, detailTop + 64, 13, MUTED_TEXT_COLOR);
    }
    else
    {
        float valueX = LEFT_X + 100;
        float y = detailTop + 58;
        drawDetail(window, "ID / Age", to_string(patient->id) + "  /  " + to_string(patient->age) + " years", LEFT_X + 20, y, valueX);
        drawDetail(window, "Name", shortenText(patient->name, 24), LEFT_X + 20, y + 26, valueX);
        drawDetail(window, "Address", shortenText(patient->address, 24), LEFT_X + 20, y + 52, valueX);
        drawDetail(window, "Area", hospitalSystem.cityMap.getName(patient->locationId), LEFT_X + 20, y + 78, valueX);
        drawText(window, "Severity", LEFT_X + 20, y + 106, 13, MUTED_TEXT_COLOR);
        float pillWidth = drawPill(window, to_string(patient->severity) + " / 10", valueX, y + 103, severityColor(patient->severity));
        drawPill(window, severityLabel(patient->severity), valueX + pillWidth + 6, y + 103, severityColor(patient->severity));
        drawText(window, "Status", LEFT_X + 20, y + 136, 13, MUTED_TEXT_COLOR);
        drawPill(window, patientStatusLabel(patient->status), valueX, y + 133, patientStatusColor(patient->status));
        if (patient->status != STATUS_WAITING)
            drawText(window, "A" + to_string(patient->ambulanceId) + "  ->  " + hospitalSystem.cityMap.getName(patient->hospitalId),
                     valueX, y + 162, 12, MUTED_TEXT_COLOR);
        drawText(window, shortenText(patient->symptoms, 44), LEFT_X + 20, y + 188, 11, MUTED_TEXT_COLOR);
    }
    newSeverityBox.draw(window);
    updateButton.draw(window, mouseX, mouseY);
    deleteButton.draw(window, mouseX, mouseY);

    // ---- table: all patients, newest first, found one by one with the hash table
    drawCard(window, RIGHT_X, CONTENT_TOP, RIGHT_WIDTH, CONTENT_BOTTOM - CONTENT_TOP, "All Patients");
    float tableTop = CONTENT_TOP + 52;
    float columnX[5] = { RIGHT_X + 20, RIGHT_X + 56, RIGHT_X + 200, RIGHT_X + 318, RIGHT_X + 450 };
    string headings[5] = { "ID", "NAME", "AREA", "SEVERITY", "STATUS" };
    drawRectangle(window, RIGHT_X + 1, tableTop, RIGHT_WIDTH - 2, 30, BACKGROUND_COLOR);
    for (int i = 0; i < 5; i++)
        drawBoldText(window, headings[i], columnX[i], tableTop + 8, 11, MUTED_TEXT_COLOR);

    int skip = recordsPage * ROWS_PER_PAGE;
    int row = 0;
    for (int id = hospitalSystem.getLastPatientId(); id >= 1 && row < ROWS_PER_PAGE; id--)
    {
        Patient* current = hospitalSystem.findPatient(id);   // hash table search, O(1)
        if (current == nullptr)
            continue;
        if (skip > 0)
        {
            skip--;
            continue;
        }
        float rowY = tableTop + 30 + row * 42;
        if (current->id == searchedPatientId)
            drawRectangle(window, RIGHT_X + 1, rowY, RIGHT_WIDTH - 2, 42, lightColor(BLUE));
        drawRectangle(window, RIGHT_X + 20, rowY + 41, RIGHT_WIDTH - 40, 1, BORDER_COLOR);
        drawText(window, to_string(current->id), columnX[0], rowY + 12, 13, MUTED_TEXT_COLOR);
        drawBoldText(window, shortenText(current->name, 18), columnX[1], rowY + 12, 13, TEXT_COLOR);
        drawText(window, hospitalSystem.cityMap.getName(current->locationId), columnX[2], rowY + 12, 13, TEXT_COLOR);
        drawPill(window, to_string(current->severity) + "  " + severityLabel(current->severity), columnX[3], rowY + 10, severityColor(current->severity));
        drawPill(window, patientStatusLabel(current->status), columnX[4], rowY + 10, patientStatusColor(current->status));
        row++;
    }
    if (hospitalSystem.patientTable.getCount() == 0)
        drawText(window, "No patients yet. Answer a call to add one.", RIGHT_X + 20, tableTop + 46, 13, MUTED_TEXT_COLOR);

    int pageCount = (hospitalSystem.patientTable.getCount() + ROWS_PER_PAGE - 1) / ROWS_PER_PAGE;
    if (pageCount < 1)
        pageCount = 1;
    drawText(window, "Page " + to_string(recordsPage + 1) + " of " + to_string(pageCount) + "   |   " +
             to_string(hospitalSystem.patientTable.getCount()) + " patients",
             RIGHT_X + 20, CONTENT_BOTTOM - 40, 12, MUTED_TEXT_COLOR);
    previousPageButton.draw(window, mouseX, mouseY);
    nextPageButton.draw(window, mouseX, mouseY);
}

// ---------------------------------------------------------------- click handlers

// Reacts to a click on the call center screen (add call, answer call, pick area on map). O(V + E)
void handleCallsClick(int mouseX, int mouseY)
{
    if (addCallButton.isClicked(mouseX, mouseY))
    {
        int age;
        if (!readNumber(ageBox, "Age", age))
            return;
        string message;
        bool added = hospitalSystem.receiveCall(nameBox.value, age, addressBox.value, selectedLocation, message);
        setStatus(message, !added);
        if (added)
        {
            nameBox.clear();
            ageBox.clear();
            addressBox.clear();
            selectedLocation = -1;
        }
    }
    else if (previousAreaButton.isClicked(mouseX, mouseY) || nextAreaButton.isClicked(mouseX, mouseY))
    {
        // go to the previous or next area in the map file, skipping hospitals
        CityGraph& map = hospitalSystem.cityMap;
        int step = nextAreaButton.isClicked(mouseX, mouseY) ? 1 : -1;
        int count = map.getLocationCount();
        int area = selectedLocation;
        if (area < 0)
            area = (step == 1) ? count - 1 : 0;
        for (int tries = 0; tries < count; tries++)
        {
            area = (area + step + count) % count;    // wrap around at the ends
            if (!map.isHospital(area))
                break;
        }
        if (count > 0 && !map.isHospital(area))
        {
            selectedLocation = area;
            setStatus("Caller's area: " + map.getName(area) + ".", false);
        }
    }
    else if (answerCallButton.isClicked(mouseX, mouseY))
    {
        string message;
        bool answered = hospitalSystem.answerNextCall(message);
        setStatus(message, !answered);
        if (answered)
        {
            resetAssessment();
            currentScreen = SCREEN_ASSESS;
        }
        else if (hospitalSystem.hasCurrentCall)
        {
            currentScreen = SCREEN_ASSESS;     // a call is already open: go back to it
        }
    }
    else if (mouseX >= MAP_X && mouseX <= MAP_X + MAP_WIDTH && mouseY >= MAP_Y && mouseY <= MAP_Y + MAP_HEIGHT)
    {
        // find the closest place (not a hospital) to the click, within 20 pixels
        CityGraph& map = hospitalSystem.cityMap;
        int closest = -1;
        float closestDistance = 20 * 20;
        for (int i = 0; i < map.getLocationCount(); i++)
        {
            float dx = mapX(i) - mouseX;
            float dy = mapY(i) - mouseY;
            if (!map.isHospital(i) && dx * dx + dy * dy < closestDistance)
            {
                closest = i;
                closestDistance = dx * dx + dy * dy;
            }
        }
        if (closest != -1)
        {
            selectedLocation = closest;
            setStatus("Caller's area: " + map.getName(closest) + ".", false);
        }
    }
}

// Reacts to a click on the assessment screen (yes, no, restart, save and dispatch). O(log n + V^2 + E)
void handleAssessClick(int mouseX, int mouseY)
{
    DecisionTree& tree = hospitalSystem.decisionTree;
    string message;

    if (!hospitalSystem.hasCurrentCall)
    {
        if (emptyAnswerButton.isClicked(mouseX, mouseY))
        {
            bool answered = hospitalSystem.answerNextCall(message);
            setStatus(message, !answered);
            if (answered)
                resetAssessment();
        }
        return;
    }

    if (!tree.isFinished() && yesButton.isClicked(mouseX, mouseY))
    {
        rememberAnswer(tree.getCurrentText(), true);
        tree.answer(true);
        questionsAnswered++;
    }
    else if (!tree.isFinished() && noButton.isClicked(mouseX, mouseY))
    {
        rememberAnswer(tree.getCurrentText(), false);
        tree.answer(false);
        questionsAnswered++;
    }
    else if (restartButton.isClicked(mouseX, mouseY))
    {
        tree.restart();
        resetAssessment();
        setStatus("Questions started again.", false);
    }
    else if (tree.isFinished() && dispatchButton.isClicked(mouseX, mouseY))
    {
        bool saved = hospitalSystem.registerAssessedPatient(tree.getCurrentText(), tree.getCurrentSeverity(), message);
        setStatus(message, !saved);
        if (!saved)
            return;
        resetAssessment();
        if (hospitalSystem.incomingCalls.isEmpty())
        {
            currentScreen = SCREEN_DISPATCH;      // everyone assessed: watch the dispatch
        }
        else
        {
            string answerMessage;                 // more callers: answer the next one straight away
            hospitalSystem.answerNextCall(answerMessage);
            setStatus(message + " Now: " + answerMessage, false);
        }
    }
}

// Returns the ID of the patient shown in table row 'row' on the current page, or -1. O(n)
int patientIdInRow(int row)
{
    int skip = recordsPage * ROWS_PER_PAGE + row;
    for (int id = hospitalSystem.getLastPatientId(); id >= 1; id--)
    {
        if (hospitalSystem.findPatient(id) == nullptr)
            continue;
        if (skip == 0)
            return id;
        skip--;
    }
    return -1;
}

// Reacts to a click on the records screen (search, update, delete, pages, table rows). O(n)
void handleRecordsClick(int mouseX, int mouseY)
{
    string message;
    int pageCount = (hospitalSystem.patientTable.getCount() + ROWS_PER_PAGE - 1) / ROWS_PER_PAGE;

    if (searchButton.isClicked(mouseX, mouseY))
    {
        int patientId;
        if (!readNumber(patientIdBox, "Patient ID", patientId))
            return;
        Patient* patient = hospitalSystem.findPatient(patientId);   // hash table, O(1) average
        if (patient == nullptr)
        {
            setStatus("No patient with ID " + to_string(patientId) + ".", true);
            return;
        }
        searchedPatientId = patientId;
        setStatus("Found " + patient->name + " (hash table search).", false);
    }
    else if (updateButton.isClicked(mouseX, mouseY) || deleteButton.isClicked(mouseX, mouseY))
    {
        if (hospitalSystem.findPatient(searchedPatientId) == nullptr)
        {
            setStatus("Search for a patient first.", true);
            return;
        }
        if (deleteButton.isClicked(mouseX, mouseY))
        {
            bool deleted = hospitalSystem.deletePatient(searchedPatientId, message);
            setStatus(message, !deleted);
            if (deleted)
                searchedPatientId = -1;
            return;
        }
        int newSeverity;
        if (!readNumber(newSeverityBox, "New severity", newSeverity))
            return;
        bool updated = hospitalSystem.updateSeverity(searchedPatientId, newSeverity, message);
        setStatus(message, !updated);
        if (updated)
            newSeverityBox.clear();
    }
    else if (previousPageButton.isClicked(mouseX, mouseY))
    {
        if (recordsPage > 0)
            recordsPage--;
    }
    else if (nextPageButton.isClicked(mouseX, mouseY))
    {
        if (recordsPage + 1 < pageCount)
            recordsPage++;
    }
    else
    {
        // a click on a table row selects that patient
        float rowsTop = CONTENT_TOP + 52 + 30;
        if (mouseX > RIGHT_X && mouseX < RIGHT_X + RIGHT_WIDTH && mouseY >= rowsTop && mouseY < rowsTop + ROWS_PER_PAGE * 42)
        {
            int clickedId = patientIdInRow((int)((mouseY - rowsTop) / 42));
            if (clickedId != -1)
                searchedPatientId = clickedId;
        }
    }
}

// Makes the clicked text box active (only boxes on the open screen). O(1)
void selectTextBox(int mouseX, int mouseY)
{
    if (activeBox != nullptr)
        activeBox->isActive = false;
    activeBox = nullptr;

    int first = 0, last = -1;       // which boxes belong to this screen
    if (currentScreen == SCREEN_CALLS)
    {
        first = 0;
        last = 2;
    }
    else if (currentScreen == SCREEN_RECORDS)
    {
        first = 3;
        last = 4;
    }
    for (int i = first; i <= last; i++)
        if (allBoxes[i]->isClicked(mouseX, mouseY))
            activeBox = allBoxes[i];

    if (activeBox != nullptr)
        activeBox->isActive = true;
}

// Sends a mouse click to the menu or to the open screen. O(V^2 + E) at most
void handleClick(int mouseX, int mouseY)
{
    if (callsTabButton.isClicked(mouseX, mouseY))
        currentScreen = SCREEN_CALLS;
    else if (assessTabButton.isClicked(mouseX, mouseY))
        currentScreen = SCREEN_ASSESS;
    else if (dispatchTabButton.isClicked(mouseX, mouseY))
        currentScreen = SCREEN_DISPATCH;
    else if (recordsTabButton.isClicked(mouseX, mouseY))
        currentScreen = SCREEN_RECORDS;
    else if (saveButton.isClicked(mouseX, mouseY))
    {
        if (hospitalSystem.saveAllData())
            setStatus("All data saved to the data folder.", false);
        else
            setStatus("Could not save data files. Is the 'data' folder there?", true);
    }
    else if (currentScreen == SCREEN_CALLS)
        handleCallsClick(mouseX, mouseY);
    else if (currentScreen == SCREEN_ASSESS)
        handleAssessClick(mouseX, mouseY);
    else if (currentScreen == SCREEN_RECORDS)
        handleRecordsClick(mouseX, mouseY);
    else if (currentScreen == SCREEN_DISPATCH && dispatchNowButton.isClicked(mouseX, mouseY))
    {
        // the operator decides not to wait for the other callers
        string message;
        if (hospitalSystem.dispatchWaitingPatients(message, 1) > 0)
            setStatus(message, false);
        else if (hospitalSystem.waitingPatients.isEmpty())
            setStatus("No patient is waiting for an ambulance.", true);
        else
            setStatus("No free ambulance right now. The most critical patient gets the next one.", true);
    }

    selectTextBox(mouseX, mouseY);
    hospitalSystem.saveAllData();       // auto-save after every click, so nothing is lost
}

// ---------------------------------------------------------------- main

// Loads fonts, the map picture and the data, then runs the window loop until the window is closed.
int main()
{
    // our own font files first, then the normal Windows fonts as a backup
    if (!mainFont.loadFromFile("assets/Inter-Regular.otf") &&
        !mainFont.loadFromFile("C:/Windows/Fonts/segoeui.ttf") &&
        !mainFont.loadFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        cout << "Could not load the font. Run the program from the project folder." << endl;
        return 1;
    }
    if (!boldFont.loadFromFile("assets/Inter-SemiBold.otf") &&
        !boldFont.loadFromFile("C:/Windows/Fonts/seguisb.ttf") &&
        !boldFont.loadFromFile("C:/Windows/Fonts/arialbd.ttf"))
    {
        boldFont = mainFont;    // no bold font found: just use the normal one
    }
    mapPictureLoaded = mapTexture.loadFromFile("assets/islamabad_map.png");   // without it we draw a plain map

    string loadMessage;
    bool loaded = hospitalSystem.loadAllData(loadMessage);
    setStatus(loadMessage, !loaded);

    setupWidgets();

    sf::ContextSettings settings;
    settings.antialiasingLevel = 4;     // smoother circles and lines
    sf::RenderWindow window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
                            "Intelligent Healthcare Decision Support and Emergency Dispatch - Islamabad",
                            sf::Style::Titlebar | sf::Style::Close, settings);
    window.setFramerateLimit(30);
    sf::Clock frameClock;               // measures the time between two frames, to move the ambulances

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                hospitalSystem.saveAllData();
                window.close();
            }
            else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
            {
                handleClick(event.mouseButton.x, event.mouseButton.y);
            }
            else if (event.type == sf::Event::TextEntered && activeBox != nullptr)
            {
                activeBox->typeCharacter(event.text.unicode);
            }
        }

        // move the ambulances; pick-ups, arrivals and new dispatches are shown in the status bar
        float seconds = frameClock.restart().asSeconds();
        if (seconds > 0.25f)
            seconds = 0.25f;            // the window was dragged or paused: do not jump ahead
        string eventMessage;
        if (hospitalSystem.updateAmbulances(seconds, eventMessage))
        {
            setStatus(eventMessage, false);
            hospitalSystem.saveAllData();   // auto-save when an ambulance picks up or delivers a patient
        }

        sf::Vector2i mousePosition = sf::Mouse::getPosition(window);
        mouseX = mousePosition.x;
        mouseY = mousePosition.y;

        window.clear(BACKGROUND_COLOR);
        if (currentScreen == SCREEN_CALLS)
            drawCallsScreen(window);
        else if (currentScreen == SCREEN_ASSESS)
            drawAssessScreen(window);
        else if (currentScreen == SCREEN_DISPATCH)
            drawDispatchScreen(window);
        else
            drawRecordsScreen(window);
        drawSideMenu(window);
        drawStatusBar(window);
        window.display();
    }
    return 0;
}
