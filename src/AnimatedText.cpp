#include "AnimatedText.hpp"
#include "GameConstants.hpp"

#include <algorithm>
#include <iomanip>
#include <sstream>

namespace bug_toss
{
AnimatedText::AnimatedText(const sf::Font& font, unsigned int size, int totalScore)
    : totalScore_(totalScore),
      text_(font, "BUGS COLLECTED 00", size)
{
    duration_ = constants::TEXT_ANIMATION_DURATION;
    text_.setFillColor(sf::Color(230, 227, 5));
    text_.setCharacterSize(size);
}

void AnimatedText::update(sf::Time dt)
{
    if (score_ == totalScore_) return;

    // Derive the displayed score from elapsed time so the count-up always takes
    // duration_ seconds, regardless of frame rate.
    time_ += dt.asSeconds();
    const int newScore = std::min(totalScore_,
        static_cast<int>(time_ / duration_ * static_cast<float>(totalScore_)));
    if (newScore == score_) return;
    score_ = newScore;

    std::stringstream ss;
    ss << "BUGS COLLECTED " << std::setfill('0') << std::setw(2) << score_;
    text_.setString(ss.str());
}

void AnimatedText::reset()
{
    time_ = 0.f;
    score_ = 0;
    duration_ = constants::TEXT_ANIMATION_DURATION;
    text_.setString("BUGS COLLECTED 00");
}

void AnimatedText::setTotalScore(int score)
{
    totalScore_ = score;
    duration_ = constants::TEXT_ANIMATION_DURATION * (1 + totalScore_ / 200.f);
}

void AnimatedText::draw(sf::RenderTarget& target) const
{
    target.draw(text_);
}

int AnimatedText::currScore() const
{
    return score_;
}

sf::Text& AnimatedText::text()
{
    return text_;
} 
}