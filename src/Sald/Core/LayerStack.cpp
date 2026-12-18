#include "LayerStack.h"
#include "saldpch.h"

Sald::LayerStack::LayerStack() {}

Sald::LayerStack::~LayerStack() {
  for (Layer *layer : m_Layers) {
    delete layer;
  }
}

void Sald::LayerStack::PushLayer(Layer *layer) {
  m_Layers.emplace(m_Layers.begin() + m_LayerInsertIndex, layer);
  m_LayerInsertIndex++;
}

void Sald::LayerStack::PushOverlay(Layer *overlay) {
  m_Layers.emplace_back(overlay);
}
