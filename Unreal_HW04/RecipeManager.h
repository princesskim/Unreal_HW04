//RecipeManager.h

#pragma once
#include "PotionRecipe.h"

class RecipeManager
{
public:
    // 레시피 추가 후, 내부에 저장된 레시피의 포인터를 반환(없으면 nullptr)
    PotionRecipe* AddRecipe(const std::string& Name, const std::vector<std::string>& Ingredients);

    // 이름으로 1개 찾기(없으면 nullptr)
    PotionRecipe* FindRecipeByName(const std::string& Name);

    // 재료로 레시피 모두 찾기
    std::vector<PotionRecipe> FindRecipeByIngredient(const std::string& Name) const;

    // getter
    // 전체 레시피(읽기 전용 참조)
    const std::vector<PotionRecipe>& GetAllRecipes() const;

    // setter
    void UpdateRecipeIngredients(const std::string& Name, const std::vector<std::string>& Ingredients);


private:
    std::vector<PotionRecipe> Recipes_;
};
