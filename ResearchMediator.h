#pragma once

#include "Base.h"
#include <iostream>

#include "ResearchBarrack.h"

class ResearchMediator {

private:

    Base& base_;
    std::vector <std::unique_ptr<Research>> research_for_research;

public:

    ResearchMediator(Base& base) : base_(base) {
        research_for_research.push_back(std::make_unique<ResearchBarrack>(30, 30, 0));
    }

    bool research(const std::string& type) {

        Research* res = nullptr;;
        for (auto& r : research_for_research) {
            if (r->researchName() == type) {
                res = r.get(); 
                break;
            }
        }

        if (!res) {
            std::cerr << "Research failed: unknown research type.\n";
            return false;
        }

        if (base_.researched(type)) {
            std::cerr << "Research failed: has already been researched.\n";
            return false;
        }

        if (!base_.checkResearchCost(res)) {
            std::cerr << "Research failed: not enough resources.\n";
            return false;
        }

        base_.addResearch(res->clone());

        return true;
    }
};
