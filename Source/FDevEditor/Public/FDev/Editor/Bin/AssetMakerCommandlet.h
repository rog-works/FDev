// @tranp.meta: {"version":"0.9.26","module":{"hash":"491be9eb101859eac056a864559a559c","path":"FDev.Editor.Bin.AssetMakerCommandlet"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/ObjectMacros.h"
#include "Commandlets/Commandlet.h"
#include "FDev/Editor/Asset/AssetMakerFactory.h"
#include "FDev/Main/Core/Lang/DI/Locator.h"
#include "FDev/Main/Core/Core.h"
#include "AssetMakerCommandlet.generated.h"
// #include "enum.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "tranp/app/lang/annotation.h"
// #include "compatible/lang/error.h"
// enum FDevArgKeys
/**
 * コマンドランナー(アセット生成)
 */
UCLASS()
class FDEVEDITOR_API UFDevAssetMakerCommandlet : public UCommandlet {
	GENERATED_BODY()
	private: UFDevLocator* p__locator;
	public:
	/**
	 * インスタンスを生成
	 */
	UFDevAssetMakerCommandlet() : UCommandlet(), p__locator(nullptr) {}
	public:
	/**
	 * 依存を注入 @test
	 */
	UFUNCTION()
	void injection(UFDevLocator* locator) {
		this->p__locator = locator;
	}
	public:
	/**
	 *
	 * @return ロケーター
	 */
	UFDevLocator* locator() {
		if (this->p__locator == nullptr) {
			this->p__locator = UFDevAssetMakerFactory::new_locator(this->GetOuter());
		}
		return this->p__locator;
	}
	public:
	/**
	 * コマンドライン引数をパース
	 * @param argv コマンドライン引数
	 * @return (True = 強制実行, 引数一覧)
	 * @note
	 * ```
	 * ### 書式
	 * * 全文: '{実行ファイルパス}\\UnrealEditor-Cmd.exe {プロジェクトパス}.uproject -run=FDevAssetMakerCommandlet -Maker="{メーカータグ}: {ソースパス or all}, ..."'
	 * * サンプル(Maker): -Maker="mfs: all, mis: all, force"
	 * ```
	 */
	TTuple<bool, TArray<TTuple<FString, FString>>> parse_args(const FString& argv) {
		TArray<FString> blocks = String::split(argv, "-");
		blocks.RemoveAt(0);
		TArray<TTuple<FString, FString>> args = {};
		bool force = false;
		for (auto& block : blocks) {
			TArray<FString> arg_pair = String::split(String::trim(block, ' '), "=");
			if (!(arg_pair.Num() == 2 && arg_pair[0] == "Maker")) {
				continue;
			}
			FString arg_value = arg_pair[1];
			// XXX 空白が含まれない場合、二重引用符が削除されてしまう仕様への対処
			if (arg_value.StartsWith("\"") && arg_value.EndsWith("\"")) {
				arg_value = arg_value.Mid(1, arg_value.Len() - 1 - (1));
			}
			TArray<FString> pairs = String::split(arg_value, ", ");
			for (auto& pair : pairs) {
				TArray<FString> elems = String::split(pair, ": ");
				if (elems.Num() == 2) {
					args.Add({elems[0], elems[1]});
				} else if (elems[0] != "force") {
					args.Add({elems[0], "all"});
				} else {
					force = true;
				}
			}
		}
		return {force, args};
	}
	public:
	/**
	 * エントリーポイント
	 * @param argv コマンドライン引数
	 */
	int Main(const FString& argv) override {
		try {
			auto [force, args] = this->parse_args(argv);
			for (auto& [tag, target] : args) {
				this->make_asset(tag, target, force);
			}
		} catch (const CoreError& e) {
			log_error("[#error] [UFDevAssetMakerCommandlet::Main]: %s", *e.message());
		}
		return 0;
	}
	public:
	/**
	 * アセット生成
	 * @param tag モジュールタグ
	 * @param target 処理対象(アセット名 or all)
	 * @param force True = 強制実行
	 */
	void make_asset(const FString& tag, const FString& target, bool force) {
		UFDevAssetMaker* maker = UFDevAssetMakerFactory::create(tag, this->locator());
		if (target == "all") {
			maker->create_all(force);
		} else {
			maker->create(target, force);
		}
	}
};
