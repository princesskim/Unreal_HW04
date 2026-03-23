//PotionRecipe.h

#pragma once
#include <vector>
#include <string>

class PotionRecipe
{
public:
    // 멤버변수를 초기화
    PotionRecipe(const std::string& PotionName, const std::vector<std::string>& Ingredients)
        : PotionName_(PotionName), Ingredients_(Ingredients) {}

    // 멤버 변수에 접근하기 위한 Getter 함수
    const std::string& GetPotionName() const;
    const std::vector<std::string> GetIngredients() const;

    // Setter 함수
    void SetIngredients(const std::vector<std::string>& Ingredients);

private:
    std::string PotionName_;
    std::vector<std::string> Ingredients_;
};