#include "Octree.h"

void Octree::calculateBounds(BoundingRegion &out, Octant octant, BoundingRegion parentRegion) {
    glm::vec3 center = parentRegion.calculateCenter();
    if (octant == Octant::O1) {
        out = BoundingRegion(center, parentRegion.max);
    }
    else if (octant == Octant::O2) {
        out = BoundingRegion(glm::vec3(parentRegion.min.x, center.y, center.z), glm::vec3(center.x, parentRegion.max.y, parentRegion.max.z));
    }
    else if (octant == Octant::O3) {
        out = BoundingRegion(glm::vec3(parentRegion.min.x, parentRegion.min.y, center.z), glm::vec3(center.x, center.y, parentRegion.max.z));
    }
    else if (octant == Octant::O4) {
        out = BoundingRegion(glm::vec3(center.x, parentRegion.min.y, center.z), glm::vec3(parentRegion.max.x, center.y, parentRegion.max.z));
    }
    else if (octant == Octant::O5) {
        out = BoundingRegion(glm::vec3(center.x, center.y, parentRegion.min.z), glm::vec3(parentRegion.max.x, parentRegion.max.y, center.z));
    }
    else if (octant == Octant::O6) {
        out = BoundingRegion(glm::vec3(parentRegion.min.x, center.y, parentRegion.min.z), glm::vec3(center.x, parentRegion.max.y, center.z));
    }
    else if (octant == Octant::O7) {
        out = BoundingRegion(parentRegion.min, center);
    }
    else if (octant == Octant::O8) {
        out = BoundingRegion(glm::vec3(center.x, parentRegion.min.y, parentRegion.min.z), glm::vec3(parentRegion.max.x, center.y, center.z));
    }

}

Octree::node::node() : region(BoundTypes::AABB) {}

Octree::node::node(BoundingRegion bounds) : region(bounds) {}

Octree::node::node(BoundingRegion bounds, std::vector<BoundingRegion> objectList) : region(bounds) {
    objects.insert(objects.end(), objectList.begin(), objectList.end());
}

void Octree::node::addToPending(RigidBody* instance, trie::Trie<Model*> models)
{
    //get all bounding regions of model
    for (BoundingRegion br : models[instance->modelId]->boundingRegions) {
        br.instance = instance;
        br.transform();
        queue.push(br);
    }

}

void Octree::node::build()
{
    //no objects or object too small
    if (objects.size() <= 1) {
        treeBuilt = true;
        treeReady = true;

        return;
    }

    glm::vec3 dimensions = region.calculateDimensions();
    for (int i = 0; i < 3;i++) {
        if (dimensions[i] < MIN_BOUNDS) {
            treeBuilt = true;
            treeReady = true;

            return;
        }
    }

    //create regions
    BoundingRegion octants[NO_CHILDREN];
    
    for (int i = 0; i < NO_CHILDREN;i++) {
        calculateBounds(octants[i], (Octant)(1 << i), region);
    }


    // octant placement
    std::vector<BoundingRegion> octLists[NO_CHILDREN];
    std::stack<int> delList;

    for (int i = 0, length = objects.size(); i < length ;i++) {
        BoundingRegion br = objects[i];
        for (int j = 0; j < NO_CHILDREN; j++) {
            if (octants[j].containsRegion(br)) {
                octLists[j].push_back(br);
                delList.push(i);
                break;
            }
        }
    }

    //delList deletion
    while (delList.size() != 0) {
        objects.erase(objects.begin() + delList.top());
        delList.pop();
    }

    // populate octants
    for (int i = 0; i < NO_CHILDREN;i++) {
        if (octLists[i].size() != 0) {
            children[i] = new node(octants[i], octLists[i]);
            State::activateIndex(&activeOctants, i);
            children[i]->parent = this;
            children[i]->build();
            hasChildren = true;
        }
    }
    
    treeBuilt = true;
    treeReady = true;
    

}

void Octree::node::update(Box &box)
{
    if (treeBuilt && treeReady) {

        box.positions.push_back(region.calculateCenter());
        box.sizes.push_back(region.calculateDimensions());

        if (objects.size() == 0)
        {
            if (!hasChildren) {
                if (currentLifeSpan == -1) {
					currentLifeSpan = maxLifeSpan;

				}
                else if (currentLifeSpan > 0) {
                    currentLifeSpan--;
                }
            }
        }
        else {
            if (currentLifeSpan != -1)
            {
                if (maxLifeSpan <= 64) {
                    //extend lifespan
                    maxLifeSpan <<= 2;
                }
            }
        }

        //if no object delete
        for (int i = 0, listSize = objects.size(); i < listSize; i++) {
            if (State::isActive(&objects[i].instance->state, INSTANCE_DEAD)) {
                objects.erase(objects.begin() + i);

				//removed element, decreement i,size
                i--;
				listSize--;
            }
        }

        std::stack<std::pair<int, BoundingRegion>> movedObjects;
        for (int i = 0, listSize = objects.size(); i < listSize;i++) {
            if (State::isActive(&objects[i].instance->state, INSTANCE_MOVED)) {
                objects[i].transform();
                movedObjects.push({ i,objects[i] });
            }
            box.positions.push_back(objects[i].calculateCenter());
            box.sizes.push_back(objects[i].calculateDimensions());
        }

        // remove death branches
        unsigned char flags = activeOctants;
        for (int i = 0; flags > 0; flags >>= 1, i++) {
            if (State::isIndexActive(&flags, 0) && children[i]->currentLifeSpan == 0) {
                if (children[i]->objects.size() > 0) {
					children[i]->currentLifeSpan = -1;
                }
                else {
                    children[i] = nullptr;
                    State::deactivateIndex(&activeOctants, i);
                }
            }
        }
        

        //update childs
        if (children != nullptr) {
            for (unsigned char flags = activeOctants, i = 0; flags > 0; flags >>= 1, i++) {
                if (State::isIndexActive(&flags, 0)) {
                    if (children[i] != nullptr) {
                        children[i]->update(box);
                    }
                }
            }
        }

        // move the objects to new nodes
        BoundingRegion movedObj;
        while (movedObjects.size() != 0) {
            movedObj = movedObjects.top().second;
            node* current = this;

            //move the object upwards to the parent
            while (!current->region.containsRegion(movedObj)) {
                if (current->parent != nullptr) {
                    current = current->parent;
                }
                else {
                    break;
                }
            }

            objects.erase(objects.begin() + movedObjects.top().first);
            movedObjects.pop();
            current->insert(movedObj);
        }
    }
    else {
        // process pending
        if (queue.size() > 0) {
            processPending();
        }
    }
}

void Octree::node::processPending()
{
    if (!treeBuilt) {
        while (queue.size() != 0) {
            objects.push_back(queue.front());
            queue.pop();
        }
        build();
    }
    else {
        while (queue.size() != 0) {
            insert(queue.front());
            queue.pop();
        }
    }
}

bool Octree::node::insert(BoundingRegion obj)
{
    //termination
    
    glm::vec3 dimensions = region.calculateDimensions();
    if (objects.size() == 0 || dimensions.x < MIN_BOUNDS || dimensions.y < MIN_BOUNDS || dimensions.z < MIN_BOUNDS) {
        objects.push_back(obj);
        return true;
    }

    //is obj fit in this node
    if (!region.containsRegion(obj))
    {
        return parent == nullptr ? false : parent->insert(obj);
    }

    //create regions that are not defined
    BoundingRegion octants[NO_CHILDREN];
    for (int i = 0; i < NO_CHILDREN; i++) {
        if (children[i] != nullptr) {
            octants[i] = children[i]->region;
        }
        else {
            calculateBounds(octants[i], (Octant)(1 << i), region);
        }
    }

    std::vector<BoundingRegion> octLists[NO_CHILDREN];
    objects.push_back(obj);

    for (int i = objects.size() - 1; i >= 0;i--) {
		for (int j = 0;j < NO_CHILDREN;j++) {
			if (octants[j].containsRegion(objects[i])) {
				octLists[j].push_back(objects[i]);
				objects.erase(objects.begin() + i);
				break;
			}
		}
    }

    // Populate octants
    /*for (int i = 0; i < NO_CHILDREN;i++) {
        if (octLists[i].size() != 0) {
            if (children[i])
            {
                for (int j = 0, length = octLists[i].size(); i < length;i++)
                {
                    children[i]->insert(octLists[i][j]);
                }
            }
            else {
                children[i] = new node(octants[i], octLists[i]);
                State::activateIndex(&activeOctants, i);
                children[i]->parent = this;
                children[i]->build();
                hasChildren = true;
            }
        }
    }*/


    
    //fit obj into some region
    for (int i = 0; i < NO_CHILDREN; i++) {
        if (octants[i].containsRegion(obj)) {
            if (children[i] != nullptr) {
                return children[i]->insert(obj);
            }
            else {
                children[i] = new node(octants[i], { obj });
                State::activateIndex(&activeOctants, i);
                children[i]->parent = this;
                children[i]->build();
                hasChildren = true;
                return true;
            }
        }
    }

    //does not fit to childrens
    //objects.push_back(obj);
    return true;
}

void Octree::node::destroy()
{
    if (children != nullptr) {
        for (int flags = activeOctants, i = 0; flags > 0;flags >>= 1,i++) {
            if (State::isActive(&flags, 0))
            {
                if (children[i] != nullptr) {
                    children[i]->destroy();
                    children[i] = nullptr;
                }
            }
        }
    }

    objects.clear();
    while (queue.size() != 0)
    {
        queue.pop();
    }
}
