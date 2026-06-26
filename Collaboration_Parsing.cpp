//#include <iostream>
//#include <cstring>
//#include "tinyxml2.h"
//
//using namespace tinyxml2;
//using namespace std;
//
//int countExactRecursive(XMLElement* root, const char* name) {
//    int count = 0;
//    for (XMLElement* elem = root->FirstChildElement(); elem; elem = elem->NextSiblingElement()) {
//        if (strcmp(elem->Name(), name) == 0)
//            count++;
//        count += countExactRecursive(elem, name);
//    }
//    return count;
//}
//
//int countAnnotationsRecursive(XMLElement* root) {
//    int count = 0;
//    for (XMLElement* elem = root->FirstChildElement(); elem; elem = elem->NextSiblingElement()) {
//        const char* type = elem->Attribute("ArtifactType");
//        if (type && strcmp(type, "Annotation") == 0)
//            count++;
//        count += countAnnotationsRecursive(elem);
//    }
//    return count;
//}
//
//int countPools(XMLElement* root) {
//    int count = 0;
//    for (XMLElement* elem = root->FirstChildElement();
//        elem; elem = elem->NextSiblingElement()) {
//        if (strcmp(elem->Name(), "Pool") == 0) {
//            const char* poolName = elem->Attribute("Name");
//            if (poolName && strlen(poolName) > 0 && strcmp(poolName, "Default Pool") != 0)
//                count++;
//        }
//        count += countPools(elem);   // recursive search
//    }
//    return count;
//}
//
//int countLanes(XMLElement* root) {
//    int count = 0;
//    for (XMLElement* elem = root->FirstChildElement();
//        elem; elem = elem->NextSiblingElement()) {
//
//        if (strcmp(elem->Name(), "Lane") == 0) {
//            const char* laneName = elem->Attribute("Name");
//            if (laneName && strlen(laneName) > 0)
//                count++;
//        }
//        count += countLanes(elem);   // recursive search
//    }
//    return count;
//}
//
//
//int countSequenceFlows(XMLElement* root) {
//    int count = 0;
//    for (XMLElement* t = root->FirstChildElement("Transition"); t; t = t->NextSiblingElement("Transition")) {
//        count++;
//    }
//    for (XMLElement* e = root->FirstChildElement(); e; e = e->NextSiblingElement()) {
//        count += countSequenceFlows(e);
//    }
//    return count;
//}
//
//struct GatewayCount {
//    int total = 0;
//    int xorCount = 0;
//    int andCount = 0;
//    int orCount = 0;
//};
//
//GatewayCount countGatewaysRecursive(XMLElement* root) {
//    GatewayCount g;
//
//    for (XMLElement* act = root->FirstChildElement("Activity"); act; act = act->NextSiblingElement("Activity")) {
//
//        XMLElement* route = act->FirstChildElement("Route");
//        if (route) {
//            g.total++;
//
//            const char* gt = route->Attribute("GatewayType");
//
//            if (gt) {
//                string s = gt;
//                for (auto& c : s) c = toupper(c);
//
//                if (s == "XOR" || s == "EXCLUSIVE")
//                    g.xorCount++;
//                else if (s == "AND" || s == "PARALLEL")
//                    g.andCount++;
//                else if (s == "OR" || s == "INCLUSIVE")
//                    g.orCount++;
//                else
//                    g.xorCount++;
//            }
//            else {
//                g.xorCount++;
//            }
//        }
//    }
//
//    for (XMLElement* e = root->FirstChildElement(); e; e = e->NextSiblingElement()) {
//        GatewayCount sub = countGatewaysRecursive(e);
//
//        g.total += sub.total;
//        g.xorCount += sub.xorCount;
//        g.andCount += sub.andCount;
//        g.orCount += sub.orCount;
//    }
//
//    return g;
//}
//
//int main() {
//
//    XMLDocument doc;
//    if (doc.LoadFile("C:\\Users\\Admin\\OneDrive - FAST National University\\FAST\\Semester 5\\BPE\\Project\\Collaboration\\Collab.xpdl") != XML_SUCCESS) {
//        cout << "Error loading XPDL file!\n";
//        return -1;
//    }
//
//    XMLElement* root = doc.RootElement();
//    if (!root) return -1;
//
//    int startEvents = countExactRecursive(root, "StartEvent");
//    int intEvents = countExactRecursive(root, "IntermediateEvent");
//    int endEvents = countExactRecursive(root, "EndEvent");
//    int totalEvents = startEvents + intEvents + endEvents;
//
//    int userTasks = countExactRecursive(root, "TaskUser");
//    int serviceTasks = countExactRecursive(root, "TaskService");
//    int scriptTasks = countExactRecursive(root, "TaskScript");
//    int manualTasks = countExactRecursive(root, "TaskManual");
//    int receiveTasks = countExactRecursive(root, "TaskReceive");
//    int sendTasks = countExactRecursive(root, "TaskSend");
//
//    int tasksTotal = userTasks + serviceTasks + scriptTasks + manualTasks + receiveTasks + sendTasks;
//
//    int subprocesses = countExactRecursive(root, "SubProcess");
//    int totalActivities = tasksTotal + subprocesses;
//
//    GatewayCount gateways = countGatewaysRecursive(root);
//
//    int dataObjects = countExactRecursive(root, "DataObject");
//    int groups = countExactRecursive(root, "Group");
//    int annotations = countAnnotationsRecursive(root);
//    int totalArtifacts = dataObjects + groups + annotations;
//
//    int seqFlows = countSequenceFlows(root);
//    int msgFlows = countExactRecursive(root, "MessageFlow");
//    int assoc = countExactRecursive(root, "Association");
//    int totalConnecting = seqFlows + msgFlows + assoc;
//
//    int pools = countPools(root);
//    int lanes = countLanes(root);
//    int totalSwimlanes = pools + lanes;
//
//    cout << "BPMN Model Elements:\n\n";
//
//    cout << "  Total Events: " << totalEvents << "\n";
//    cout << "     Start Events: " << startEvents << "\n";
//    cout << "     Intermediate Events: " << intEvents << "\n";
//    cout << "     End Events: " << endEvents << "\n\n";
//
//    cout << "  Total Activities: " << totalActivities << "\n";
//    cout << "     Tasks: " << tasksTotal << "\n";
//    cout << "       User Tasks: " << userTasks << "\n";
//    cout << "       Service Tasks: " << serviceTasks << "\n";
//    cout << "       Script Tasks: " << scriptTasks << "\n";
//    cout << "       Manual Tasks: " << manualTasks << "\n";
//    cout << "       Receive Tasks: " << receiveTasks << "\n";
//    cout << "       Send Tasks: " << sendTasks << "\n";
//    cout << "     Sub Processes: " << subprocesses << "\n\n";
//
//    cout << "  Total Gateways: " << gateways.total << "\n";
//    cout << "     XOR Gateways: " << gateways.xorCount << "\n";
//    cout << "     AND Gateways: " << gateways.andCount << "\n";
//    cout << "     OR Gateways: " << gateways.orCount << "\n\n";
//
//    cout << "  Total Artifacts: " << totalArtifacts << "\n";
//    cout << "     Data Objects: " << dataObjects << "\n";
//    cout << "     Groups: " << groups << "\n";
//    cout << "     Annotations: " << annotations << "\n\n";
//
//    cout << "  Total Connecting Objects: " << totalConnecting << "\n";
//    cout << "     Sequence Flows: " << seqFlows << "\n";
//    cout << "     Message Flows: " << msgFlows << "\n";
//    cout << "     Associations: " << assoc << "\n\n";
//
//    cout << "  Total Swimlanes: " << totalSwimlanes << "\n";
//    cout << "     Pools: " << pools << "\n";
//    cout << "     Lanes: " << lanes << "\n";
//
//    return 0;
//}
