// RecipeManager.cpp

#include <iostream>
#include "RecipeManager.h"

// 레시피 추가 후, 내부에 저장된 레시피의 포인터를 반환
PotionRecipe* RecipeManager::AddRecipe(const std::string& Name, const std::vector<std::string>& Ingredients) {
    
    Recipes_.push_back(PotionRecipe(Name, Ingredients));
    return &(Recipes_.back()); // 새로 추가한 레시피의 주소
}

// 이름으로 1개 찾기(없으면 nullptr)
PotionRecipe* RecipeManager::FindRecipeByName(const std::string& Name) {
    for (PotionRecipe& recipe : Recipes_) {
        if (recipe.GetPotionName() == Name) {
            return &recipe;
        }
    }
    std::cout << "등록된 레시피가 없습니다." << std::endl;
    return nullptr;
}

// 재료로 레시피 모두 찾기
std::vector<PotionRecipe> RecipeManager::FindRecipeByIngredient(const std::string& Name) const {
    std::vector<PotionRecipe> Founded;
    for (const PotionRecipe& recipe : Recipes_) {
        for (const std::string& temp : recipe.GetIngredients()) {
            if (temp == Name) {
                Founded.push_back(recipe);
                break;
            }
        }
    }
    if (Founded.empty()) {
        std::cout << "등록된 레시피가 없습니다." << std::endl;
        Founded.push_back(PotionRecipe("none", { "none" }));
    }

    return Founded;
}

// getter
// 전체 레시피(읽기 전용 참조)
const std::vector<PotionRecipe>& RecipeManager::GetAllRecipes() const {
    return Recipes_;
}

// setter
void RecipeManager::UpdateRecipeIngredients(const std::string& Name, const std::vector<std::string>& Ingredients) {
    PotionRecipe* ptr = FindRecipeByName(Name);
    ptr->SetIngredients(Ingredients);
}