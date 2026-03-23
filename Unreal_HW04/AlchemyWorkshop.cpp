//AlchemyWorkshop.cpp

#include "AlchemyWorkshop.h"

// 새로운 레시피 추가
// 레시피 이름이 같은 경우, 덮어쓰기
void AlchemyWorkshop::AddRecipe(const std::string& PotionName, const std::vector<std::string>& Ingredients) {
    for (const PotionRecipe& recipe : recipeManager.GetAllRecipes()) {
        if (recipe.GetPotionName() == PotionName) {
            recipeManager.UpdateRecipeIngredients(PotionName, Ingredients);
            std::cout << ">> 레시피 '" << PotionName << "'이(가) 수정되었습니다." << std::endl;
            return;
        }
    }
    recipeManager.AddRecipe(PotionName, Ingredients);
    stockManager.InitializeStock(PotionName);
    std::cout << ">> 새로운 레시피 '" << PotionName << "'이(가) 추가되었습니다." << std::endl;
}

// 모든 레시피 출력
void AlchemyWorkshop::DisplayAllRecipes() const {
    if (recipeManager.GetAllRecipes().empty()) {
        std::cout << "아직 등록된 레시피가 없습니다." << std::endl;
        return;
    }

    std::cout << "\n--- [ 전체 레시피 목록 ] ---" << std::endl;
    for (size_t i = 0; i < recipeManager.GetAllRecipes().size(); ++i) {
        std::cout << "- 물약 이름: " << recipeManager.GetAllRecipes()[i].GetPotionName() << std::endl;
        std::cout << "  > 필요 재료: ";

        // 재료 목록을 순회하며 출력
        for (size_t j = 0; j < recipeManager.GetAllRecipes()[i].GetIngredients().size(); ++j) {
            std::cout << recipeManager.GetAllRecipes()[i].GetIngredients()[j];
            // 마지막 재료가 아니면 쉼표로 구분
            if (j < recipeManager.GetAllRecipes()[i].GetIngredients().size() - 1) {
                std::cout << ", ";
            }
        }
        std::cout << std::endl;

        std::cout << "  > 재고: ";
        std::cout << stockManager.GetStock(recipeManager.GetAllRecipes()[i].GetPotionName());
        std::cout << std::endl;
    }
    std::cout << "---------------------------\n";
}

// 이름으로 레시피 검색
// 물약 이름이 동일한 경우는 없다고 가정
PotionRecipe AlchemyWorkshop::SearchRecipeByName(const std::string& name) const {
    for (const PotionRecipe& recipe : recipeManager.GetAllRecipes()) {
        if (recipe.GetPotionName() == name) {
            return recipe;
        }
    }
    std::cout << "등록된 레시피가 없습니다." << std::endl;
    return PotionRecipe("none", {"none"});
}

// 특정 재료를 사용하는 모든 레시피 검색
std::vector<PotionRecipe> AlchemyWorkshop::SearchRecipeByIngredient(const std::string& ingredient) const {
    std::vector<PotionRecipe> Founded;
    for (const PotionRecipe& recipe : recipeManager.GetAllRecipes()) {
        for (const std::string& temp : recipe.GetIngredients()) {
            if (temp == ingredient) {
                Founded.push_back(recipe);
                break;
            }
        }
    }
    if (Founded.empty()) {
        std::cout << "등록된 레시피가 없습니다." << std::endl;
        return { PotionRecipe("none", {"none"}) };
    }
    
    return Founded;
}


// 재고 조회 (이름)
int AlchemyWorkshop::GetStockByName(const std::string& name) const {
    return stockManager.GetStock(name);
}

// 레시피 이름으로 지급
bool AlchemyWorkshop::DispensePotionByName(const std::string& name) {
    if (stockManager.DispensePotion(name)) {
        return true;
    }
    else {
        return false;
    }
    
}

// 재료 이름으로 지급
// 해당 재료를 포함하는 레시피들 중, 재고 있는 것들을 지급처리
// 반환: 실제로 지급된 물약 이름 목록(없으면 빈 벡터)
std::vector<std::string> AlchemyWorkshop::DispensePotionsByIngredient(const std::string& ingredient) {
    
    std::vector<std::string> dispenseList;
    std::vector<PotionRecipe> founded = recipeManager.FindRecipeByIngredient(ingredient);

    for (PotionRecipe recipe : founded) {
        if (stockManager.DispensePotion(recipe.GetPotionName())) {
            dispenseList.push_back(recipe.GetPotionName());
        }
    }
    return dispenseList;
}

// 공병 반환
void AlchemyWorkshop::ReturnPotionByName(const std::string& name) {
    stockManager.ReturnPotion(name);
}