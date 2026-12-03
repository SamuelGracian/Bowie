#include "bowMaterial.h"
#include "bowGraphicsAPI.h"
#include "bowGraphicsAPI.h"

namespace bowEngineSDK
{

const COMPONENT_TAG::E
MaterialComponent::kComponentTag = COMPONENT_TAG::Texture;

void
MaterialComponent::loadTexture(const Map<MATERIAL_TEXTURES::E, String>& texturePath) {
  for (const auto& texturePair : texturePath) {
    SPtr<Texture2D> texture =
      GraphicsAPI::instance().createTexture2DFromFile(texturePair.second);
    if (texture) {
      textures[texturePair.first] = texture;
    }
    else {
      BOW_LOG_ERROR("Failed to load texture" << texturePair.second << std::endl);
    }
  }
}

void
MaterialComponent::setMaterial() const {
  GraphicsAPI& grapi = GraphicsAPI::instance();
  for (const auto& texturePair : textures) {
    if (!texturePair.second) {
      BOW_LOG_ERROR("Texture not loaded for type" << 
                    static_cast<int> (texturePair.first) << std::endl);
      continue;
    }
    grapi.setTexture2D(static_cast<uint32>(texturePair.first), texturePair.second);
  }
}

bool
MaterialComponent::isValid()const {
  if (textures.empty()) {
    BOW_LOG_ERROR("Empty textures map" << std::endl);
    return false;
  }
  return true;
}

COMPONENT_TAG::E
MaterialComponent::getTag() const {
  return kComponentTag;
}


}