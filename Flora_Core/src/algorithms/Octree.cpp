//#include "Octree.h"
//#include "src/graphics/models/Box.hpp"
//
//
//void Octree::calculateBounds(BoundingRegion &out, Octant octant, BoundingRegion parentRegion) {
//    glm::vec3 center = parentRegion.calculateCenter();
//    if (octant == Octant::O1) {
//        out = BoundingRegion(center, parentRegion.max);
//    }
//    else if (octant == Octant::O2) {
//        out = BoundingRegion(glm::vec3(parentRegion.min.x, center.y, center.z), glm::vec3(center.x, parentRegion.max.y, parentRegion.max.z));
//    }
//    else if (octant == Octant::O3) {
//        out = BoundingRegion(glm::vec3(parentRegion.min.x, parentRegion.min.y, center.z), glm::vec3(center.x, center.y, parentRegion.max.z));
//    }
//    else if (octant == Octant::O4) {
//        out = BoundingRegion(glm::vec3(center.x, parentRegion.min.y, center.z), glm::vec3(parentRegion.max.x, center.y, parentRegion.max.z));
//    }
//    else if (octant == Octant::O5) {
//        out = BoundingRegion(glm::vec3(center.x, center.y, parentRegion.min.z), glm::vec3(parentRegion.max.x, parentRegion.max.y, center.z));
//    }
//    else if (octant == Octant::O6) {
//        out = BoundingRegion(glm::vec3(parentRegion.min.x, center.y, parentRegion.min.z), glm::vec3(center.x, parentRegion.max.y, center.z));
//    }
//    else if (octant == Octant::O7) {
//        out = BoundingRegion(parentRegion.min, center);
//    }
//    else if (octant == Octant::O8) {
//        out = BoundingRegion(glm::vec3(center.x, parentRegion.min.y, parentRegion.min.z), glm::vec3(parentRegion.max.x, center.y, center.z));
//    }
//
//}
//
//Octree::node::node() : region(BoundTypes::AABB) {}
//
//Octree::node::node(BoundingRegion bounds) : region(bounds) {}
//
//Octree::node::node(BoundingRegion bounds, std::vector<BoundingRegion> objectList) : region(bounds) {
//    objects.insert(objects.end(), objectList.begin(), objectList.end());
//}
//
//void Octree::node::addToPending(RigidBody* instance, trie::Trie<Model*> models)
//{
//    //get all bounding regions of model
//    for (BoundingRegion br : models[instance->modelId]->boundingRegions) {
//        br.instance = instance;
//        br.transform();
//        queue.push(br);
//    }
//
//}
//
//void Octree::node::build()
//{
//
//    //create regions
//    BoundingRegion octants[NO_CHILDREN];
//
//    // octant placement
//    std::vector<BoundingRegion> octLists[NO_CHILDREN];
//
//    glm::vec3 dimensions = region.calculateDimensions();
//
//    //no objects or object too small
//    if (objects.size() <= 1) {
//        goto setVars;
//    }
//
//    for (int i = 0; i < 3;i++) {
//        if (dimensions[i] < MIN_BOUNDS) {
//            goto setVars;
//        }
//    }
//    
//    for (int i = 0; i < NO_CHILDREN;i++) {
//        calculateBounds(octants[i], (Octant)(1 << i), region);
//    }
//
//    for (int i = 0, length = objects.size(); i < length ;i++) {
//        BoundingRegion br = objects[i];
//        for (int j = 0; j < NO_CHILDREN; j++) {
//            if (octants[j].containsRegion(br)) {
//                octLists[j].push_back(br);
//                objects.erase(objects.begin() + i);
//                i--;
//                length--;
//                break;
//            }
//        }
//    }
//
//
//    // populate octants
//    for (int i = 0; i < NO_CHILDREN;i++) {
//        if (octLists[i].size() != 0) {
//            children[i] = new node(octants[i], octLists[i]);
//            State::activateIndex(&activeOctants, i);
//            children[i]->parent = this;
//            children[i]->build();
//            hasChildren = true;
//        }
//    }
//
//
//setVars:
//    treeBuilt = true;
//    treeReady = true;
//
//    for (int i = 0; i < objects.size(); i++)
//    {
//        objects[i].cell = this;
//    }
//    
//
//}
//
//void Octree::node::update(Box &box)
//{
//    if (treeBuilt && treeReady) {
//
//        box.positions.push_back(region.calculateCenter());
//        box.sizes.push_back(region.calculateDimensions());
//
//        if (objects.size() == 0)
//        {
//            if (!hasChildren) {
//                if (currentLifeSpan == -1) {
//					currentLifeSpan = maxLifeSpan;
//
//				}
//                else if (currentLifeSpan > 0) {
//                    currentLifeSpan--;
//                }
//            }
//        }
//        else {
//            if (currentLifeSpan != -1)
//            {
//                if (maxLifeSpan <= 64) {
//                    //extend lifespan
//                    maxLifeSpan <<= 2;
//                }
//            }
//        }
//
//        //if no object delete
//        for (int i = 0, listSize = objects.size(); i < listSize; i++) {
//            if (State::isActive(&objects[i].instance->state, INSTANCE_DEAD)) {
//                objects.erase(objects.begin() + i);
//
//				//removed element, decreement i,size
//                i--;
//				listSize--;
//            }
//        }
//
//        std::stack<int> movedObjects;
//        for (int i = 0, listSize = objects.size(); i < listSize;i++) {
//            if (State::isActive(&objects[i].instance->state, INSTANCE_MOVED)) {
//                objects[i].transform();
//                movedObjects.push(i);
//            }
//            box.positions.push_back(objects[i].calculateCenter());
//            box.sizes.push_back(objects[i].calculateDimensions());
//        }
//
//        // remove death branches
//        unsigned char flags = activeOctants;
//        for (int i = 0; flags > 0; flags >>= 1, i++) {
//            if (State::isIndexActive(&flags, 0) && children[i]->currentLifeSpan == 0) {
//                if (children[i]->objects.size() > 0) {
//					children[i]->currentLifeSpan = -1;
//                }
//                else {
//                    children[i] = nullptr;
//                    State::deactivateIndex(&activeOctants, i);
//                }
//            }
//        }
//        
//
//        //update childs
//        if (children != nullptr) {
//            for (unsigned char flags = activeOctants, i = 0; flags > 0; flags >>= 1, i++) {
//                if (State::isIndexActive(&flags, 0)) {
//                    if (children[i] != nullptr) {
//                        children[i]->update(box);
//                    }
//                }
//            }
//        }
//
//        // move the objects to new nodes
//        BoundingRegion movedObj;
//        while (movedObjects.size() != 0) {
//            movedObj = objects[movedObjects.top()];
//            node* current = this;
//
//            //move the object upwards to the parent
//            while (!current->region.containsRegion(movedObj)) {
//                if (current->parent != nullptr) {
//                    current = current->parent;
//                }
//                else {
//                    break;
//                }
//            }
//
//            objects.erase(objects.begin() + movedObjects.top());
//            movedObjects.pop();
//            current->insert(movedObj);
//
//			//collision detection
//            current = movedObj.cell;
//            current->checkCollisionSelf(movedObj);
//
//            current->checkCollisionChildren(movedObj);
//
//            while (current->parent)
//            {
//				current = current->parent;
//				current->checkCollisionSelf(movedObj);
//            }
//        }
//    }
//
//    else {
//        // process pending
//        if (queue.size() > 0) {
//            processPending();
//        }
//    }
//}
//
//void Octree::node::processPending()
//{
//    if (!treeBuilt) {
//        while (queue.size() != 0) {
//            objects.push_back(queue.front());
//            queue.pop();
//        }
//        build();
//    }
//    else {
//        for (int i = 0, len = queue.size(); i < len; i++) {
//			BoundingRegion br = queue.front();
//            if (region.containsRegion(br)) {
//                insert(br);
//            }
//            else {
//                br.transform();
//                queue.push(br);
//            }
//            queue.pop();
//        }
//    }
//}
//
//bool Octree::node::insert(BoundingRegion obj)
//{
//    //termination
//    
//    glm::vec3 dimensions = region.calculateDimensions();
//    if (objects.size() == 0 || dimensions.x < MIN_BOUNDS || dimensions.y < MIN_BOUNDS || dimensions.z < MIN_BOUNDS) {
//        obj.cell = this;
//        objects.push_back(obj);
//        return true;
//    }
//
//    //is obj fit in this node
//    if (!region.containsRegion(obj))
//    {
//        return parent == nullptr ? false : parent->insert(obj);
//    }
//
//    //create regions that are not defined
//    BoundingRegion octants[NO_CHILDREN];
//    for (int i = 0; i < NO_CHILDREN; i++) {
//        if (children[i] != nullptr) {
//            octants[i] = children[i]->region;
//        }
//        else {
//            calculateBounds(octants[i], (Octant)(1 << i), region);
//        }
//    }
//
//    objects.push_back(obj);
//
//	std::vector<BoundingRegion> octLists[NO_CHILDREN];
//    for (int i = 0, len = objects.size();i < len; i++) {
//        objects[i].cell = this;
//        for (int j = 0; j < NO_CHILDREN;j++) {
//            if (octants[j].containsRegion(objects[i])) {
//                octLists[j].push_back(objects[i]);
//                objects.erase(objects.begin() + i);
//                i--;
//                len--;
//                break;
//            }
//        }
//    }
//
//    for (int i = 0; i < NO_CHILDREN; i++)
//    {
//        if (octLists[i].size() != 0)
//        {
//            if (children[i])
//            {
//                for (BoundingRegion br : octLists[i])
//                {
//                    children[i]->insert(br);
//                }
//            }
//            else {
//                children[i] = new node(octants[i], octLists[i]);
//                children[i]->parent = this;
//                State::activateIndex(&activeOctants, i);
//                children[i]->build();
//                hasChildren = true;
//            }
//        }
//    }
//    return true;
//}
//
//void Octree::node::checkCollisionSelf(BoundingRegion obj)
//{
//    for (BoundingRegion br : objects)
//    {
//        if (br.instance->instanceId == obj.instance->instanceId) continue;
//
//        if (br.intersectsWith(obj))
//        {
//            unsigned int noFacesBr = br.collisionMesh ? br.collisionMesh->faces.size() : 0;
//            unsigned int noFacesObj = obj.collisionMesh ? obj.collisionMesh->faces.size() : 0;
//
//            glm::vec3 norm;
//
//            if (noFacesBr) {
//                unsigned int noFacesBr = br.collisionMesh->faces.size();
//                if (noFacesObj) {
//                    unsigned int noFacesObj = obj.collisionMesh->faces.size();
//
//                    for (unsigned int i = 0; i < noFacesBr;i++) {
//                        for (unsigned int j = 0; j < noFacesObj;j++) {
//                            if (br.collisionMesh->faces[i].collidesWithFace(br.instance, obj.collisionMesh->faces[j], obj.instance,norm)) {
//                                std::cout << "Case 1: Instance " << br.instance->instanceId << "(" << br.instance->modelId << ") collides with instance " << obj.instance->instanceId << "(" << obj.instance->modelId << ")" << std::endl;
//                                
//                                obj.instance->handleCollision(br.instance, norm);
//
//                                break;
//                            }
//                        }
//                    }
//                }
//                else {
//                    for (int i = 0; i < noFacesBr; i++) {
//                        if (br.collisionMesh->faces[i].collidesWithSphere(br.instance, obj,norm)) {
//                            std::cout << "Case 2: Instance " << br.instance->instanceId << "(" << br.instance->modelId << ") collides with instance " << obj.instance->instanceId << "(" << obj.instance->modelId << ")" << std::endl;
//                            
//                            obj.instance->handleCollision(br.instance, norm);
//                            
//                            break;
//                        }
//                    }
//                }
//            }
//            else {
//                if (noFacesObj) {
//                    unsigned int noFacesObj = obj.collisionMesh->faces.size();
//
//                    for (int i = 0; i < noFacesObj;i++) {
//                        if (obj.collisionMesh->faces[i].collidesWithSphere(obj.instance, br,norm)) {
//                            std::cout << "Case 3: Instance " << br.instance->instanceId << "(" << br.instance->modelId << ") collides with instance " << obj.instance->instanceId << "(" << obj.instance->modelId << ")" << std::endl;
//                            
//                            obj.instance->handleCollision(br.instance, norm);
//                            
//                            break;
//                        }
//                    }
//                }
//                else {
//                    std::cout << "Case 4: Instance " << br.instance->instanceId << "(" << br.instance->modelId << ") collides with instance " << obj.instance->instanceId << "(" << obj.instance->modelId << ")" << std::endl;
//                    
//                    norm = obj.center - br.center;
//                    obj.instance->handleCollision(br.instance, norm);
//                    
//                    break;
//                }
//            }
//
//        }
//    }
//}
//
//void Octree::node::checkCollisionChildren(BoundingRegion obj)
//{
//    if (children)
//    {
//        for (int flags = activeOctants, i = 0; flags > 0; flags >>= 1, i++)
//        {
//            if (State::isIndexActive(&flags, 0) && children[i]) {
//				children[i]->checkCollisionSelf(obj);
//				children[i]->checkCollisionChildren(obj);
//            }
//        }
//    }
//}
//
//void Octree::node::destroy()
//{
//    if (children != nullptr) {
//        for (int flags = activeOctants, i = 0; flags > 0;flags >>= 1,i++) {
//            if (State::isActive(&flags, 0))
//            {
//                if (children[i] != nullptr) {
//                    children[i]->destroy();
//                    children[i] = nullptr;
//                }
//            }
//        }
//    }
//
//    objects.clear();
//    while (queue.size() != 0)
//    {
//        queue.pop();
//    }
//}
