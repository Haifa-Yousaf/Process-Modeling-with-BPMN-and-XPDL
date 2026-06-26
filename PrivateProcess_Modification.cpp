#include <iostream>
#include <cstring>
#include "tinyxml2.h"

using namespace tinyxml2;
using namespace std;

int countExactRecursive(XMLElement* root, const char* name) {
    int count = 0;
    for (XMLElement* elem = root->FirstChildElement(); elem; elem = elem->NextSiblingElement()) {
        if (strcmp(elem->Name(), name) == 0)
            count++;
        count += countExactRecursive(elem, name);
    }
    return count;
}

int countAnnotationsRecursive(XMLElement* root) {
    int count = 0;
    for (XMLElement* elem = root->FirstChildElement(); elem; elem = elem->NextSiblingElement()) {
        const char* type = elem->Attribute("ArtifactType");
        if (type && strcmp(type, "Annotation") == 0)
            count++;
        count += countAnnotationsRecursive(elem);
    }
    return count;
}

int countPools(XMLElement* root) {
    int count = 0;
    for (XMLElement* elem = root->FirstChildElement("Pool"); elem; elem = elem->NextSiblingElement("Pool")) {
        const char* poolName = elem->Attribute("Name");
        if (poolName && strlen(poolName) > 0 && strcmp(poolName, "Default Pool") != 0)
            count++;
    }
    return count;
}

int countLanes(XMLElement* root) {
    int count = 0;
    for (XMLElement* pool = root->FirstChildElement("Pool"); pool; pool = pool->NextSiblingElement("Pool")) {
        for (XMLElement* lane = pool->FirstChildElement("Lane"); lane; lane = lane->NextSiblingElement("Lane")) {
            const char* laneName = lane->Attribute("Name");
            if (laneName && strlen(laneName) > 0)
                count++;
        }
    }
    return count;
}

int countSequenceFlows(XMLElement* root) {
    int count = 0;
    for (XMLElement* t = root->FirstChildElement("Transition"); t; t = t->NextSiblingElement("Transition")) {
        count++;
    }
    for (XMLElement* e = root->FirstChildElement(); e; e = e->NextSiblingElement()) {
        count += countSequenceFlows(e);
    }
    return count;
}

struct GatewayCount {
    int total = 0;
    int xorCount = 0;
    int andCount = 0;
    int orCount = 0;
};

GatewayCount countGatewaysRecursive(XMLElement* root) {
    GatewayCount g;

    for (XMLElement* act = root->FirstChildElement("Activity"); act; act = act->NextSiblingElement("Activity")) {

        XMLElement* route = act->FirstChildElement("Route");
        if (route) {
            g.total++;

            const char* gt = route->Attribute("GatewayType");

            if (gt) {
                string s = gt;
                for (auto& c : s) c = toupper(c);

                if (s == "XOR" || s == "EXCLUSIVE")
                    g.xorCount++;
                else if (s == "AND" || s == "PARALLEL")
                    g.andCount++;
                else if (s == "OR" || s == "INCLUSIVE")
                    g.orCount++;
                else
                    g.xorCount++;
            }
            else {
                g.xorCount++;
            }
        }
    }

    for (XMLElement* e = root->FirstChildElement(); e; e = e->NextSiblingElement()) {
        GatewayCount sub = countGatewaysRecursive(e);

        g.total += sub.total;
        g.xorCount += sub.xorCount;
        g.andCount += sub.andCount;
        g.orCount += sub.orCount;
    }

    return g;
}

int main() {

    XMLDocument doc;
    if (doc.LoadFile("Diagram 2.xpdl") != XML_SUCCESS) {
        cout << "Error loading XPDL file!\n";
        return -1;
    }

    XMLElement* root = doc.RootElement();
    if (!root) return -1;

    int startEvents = countExactRecursive(root, "StartEvent");
    int intEvents = countExactRecursive(root, "IntermediateEvent");
    int endEvents = countExactRecursive(root, "EndEvent");
    int totalEvents = startEvents + intEvents + endEvents;

    int userTasks = countExactRecursive(root, "TaskUser");
    int serviceTasks = countExactRecursive(root, "TaskService");
    int scriptTasks = countExactRecursive(root, "TaskScript");
    int manualTasks = countExactRecursive(root, "TaskManual");
    int receiveTasks = countExactRecursive(root, "TaskReceive");
    int sendTasks = countExactRecursive(root, "TaskSend");

    int tasksTotal = userTasks + serviceTasks + scriptTasks + manualTasks + receiveTasks + sendTasks;

    int subprocesses = countExactRecursive(root, "SubProcess");
    int totalActivities = tasksTotal + subprocesses;

    GatewayCount gateways = countGatewaysRecursive(root);

    int dataObjects = countExactRecursive(root, "DataObject");
    int groups = countExactRecursive(root, "Group");
    int annotations = countAnnotationsRecursive(root);
    int totalArtifacts = dataObjects + groups + annotations;

    int seqFlows = countSequenceFlows(root);
    int msgFlows = countExactRecursive(root, "MessageFlow");
    int assoc = countExactRecursive(root, "Association");
    int totalConnecting = seqFlows + msgFlows + assoc;

    int pools = countPools(root);
    int lanes = countLanes(root);
    int totalSwimlanes = pools + lanes;

    cout << "BPMN_Model_Elements:\n\n";

    cout << "  Total_Events: " << totalEvents << "\n";
    cout << "     Start_Events: " << startEvents << "\n";
    cout << "     Intermediate_Events: " << intEvents << "\n";
    cout << "     End_Events: " << endEvents << "\n\n";

    cout << "  Total_Activities: " << totalActivities << "\n";
    cout << "     Tasks: " << tasksTotal << "\n";
    cout << "       User_Tasks: " << userTasks << "\n";
    cout << "       Service_Tasks: " << serviceTasks << "\n";
    cout << "       Script_Tasks: " << scriptTasks << "\n";
    cout << "       Manual_Tasks: " << manualTasks << "\n";
    cout << "       Receive_Tasks: " << receiveTasks << "\n";
    cout << "       Send_Tasks: " << sendTasks << "\n";
    cout << "     Sub_Processes: " << subprocesses << "\n\n";

    cout << "  Total_Gateways: " << gateways.total << "\n";
    cout << "     XOR_Gateways: " << gateways.xorCount << "\n";
    cout << "     AND_Gateways: " << gateways.andCount << "\n";
    cout << "     OR_Gateways: " << gateways.orCount << "\n\n";

    cout << "  Total_Artifacts: " << totalArtifacts << "\n";
    cout << "     Data_Objects: " << dataObjects << "\n";
    cout << "     Groups: " << groups << "\n";
    cout << "     Annotations: " << annotations << "\n\n";

    cout << "  Total_Connecting_Objects: " << totalConnecting << "\n";
    cout << "     Sequence_Flows: " << seqFlows << "\n";
    cout << "     Message_Flows: " << msgFlows << "\n";
    cout << "     Associations: " << assoc << "\n\n";

    cout << "  Total_Swimlanes: " << totalSwimlanes << "\n";
    cout << "     Pools: " << pools << "\n";
    cout << "     Lanes: " << lanes << "\n";

    return 0;
}
