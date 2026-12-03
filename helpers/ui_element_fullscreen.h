#pragma once

namespace ui_element_helpers {
	template<typename TClass>
	class ImplementFullScreenElem : public TClass {
	public:
		template<typename ... arg_t> ImplementFullScreenElem(arg_t && ... arg) : TClass(std::forward<arg_t>(arg) ...) { SelfTest(); }

		BEGIN_MSG_MAP_EX(ImplementFullScreenElem)
			MSG_WM_LBUTTONDBLCLK(OnLButtonDblClk)
			CHAIN_MSG_MAP(TClass)
			END_MSG_MAP_HOOK()
	protected:
		void TriggerFullScreen() noexcept {
			try { static_api_ptr_t<ui_element_common_methods_v2>()->toggle_fullscreen(this->get_guid(), core_api::get_main_window()); } catch (...) { PFC_ASSERT(!"???"); }
		}
		bool IsFullScreen() const {
			DWORD style = this->GetWindowLong(GWL_STYLE);
			return (style & WS_MAXIMIZE) != 0 && (style & WS_CAPTION) == 0;

			return IsWindowFullScreen(this->GetParent());
		}
	private:
		void SelfTest() {
			PFC_ASSERT((this->GetWndClassInfo().m_wc.style & CS_DBLCLKS) != 0);
		}
		void OnLButtonDblClk(UINT nFlags, CPoint point) {
			TriggerFullScreen();
		}
	};
}