#include "Base.hpp"

#include "DynamicDLL.hpp"

WIN32_IMPL_INLINE
DynamicDLL::DynamicDLL(std::wstring name, bool load) : m_name(name), m_hModule(nullptr) {
    if (load) {
        Load();
    }
}

WIN32_IMPL_INLINE
DynamicDLL::~DynamicDLL() {
    Release();
}

WIN32_IMPL_INLINE
void DynamicDLL::Load() {
    if (m_hModule) {
        throw std::logic_error("Library already loaded");
    }

    HMODULE hModule = ::LoadLibrary(m_name.c_str());
    if (!hModule) {
        throw std::runtime_error("Failed to load library");
    }

    m_hModule = hModule;
}

WIN32_IMPL_INLINE
void DynamicDLL::Release() {
    if (m_hModule) {
        ::FreeLibrary(m_hModule);
        m_hModule = nullptr;
    }
}

WIN32_IMPL_INLINE
[[nodiscard]] bool DynamicDLL::IsLoaded() const noexcept {
    return m_hModule != nullptr;
}
