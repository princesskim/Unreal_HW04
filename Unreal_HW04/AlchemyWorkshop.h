//AlchemyWorkshop.h

#pragma once
#include <iostream>
#include "PotionRecipe.h"
#include "RecipeManager.h"
#include "StockManager.h"

class AlchemyWorkshop
{
public:
    // 새로운 레시피 추가
    void AddRecipe(const std::string& PotionName, const std::vector<std::string>& Ingredients);

    // 모든 레시피 출력
    void DisplayAllRecipes() const;

    // 이름으로 레시피 검색
    PotionRecipe SearchRecipeByName(const std::string& name) const;

    // 특정 재료를 사용하는 모든 레시피 검색
    std::vector<PotionRecipe> SearchRecipeByIngredient(const std::string& ingredient) const;

    // 재고 확인
    int GetStockByName(const std::string& name) const;

    // 레시피 이름으로 지급
    bool DispensePotionByName(const std::string& name);

    // 재료 이름으로 지급, 실제로 지급된 물약 이름 목록 반환
    std::vector<std::string> DispensePotionsByIngredient(const std::string& ingredient);

    // 공병 반환
    void ReturnPotionByName(const std::string& name);

private:
    RecipeManager recipeManager;
    StockManager stockManager;
};