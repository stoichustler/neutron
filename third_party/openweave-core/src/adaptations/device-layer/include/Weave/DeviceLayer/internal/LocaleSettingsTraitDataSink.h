#ifndef LOCALE_SETTINGS_TRAIT_SINK_H
#define LOCALE_SETTINGS_TRAIT_SINK_H

#include <Weave/Profiles/data-management/DataManagement.h>

class LocaleSettingsTraitDataSink : public nl::Weave::Profiles::DataManagement_Current::TraitDataSink
{
public:
 LocaleSettingsTraitDataSink();

private:
 WEAVE_ERROR SetLeafData(nl::Weave::Profiles::DataManagement::PropertyPathHandle aLeafHandle,
                            nl::Weave::TLV::TLVReader & aReader);

 enum {
  kMaxNumOfCharsPerLocale = 24
 };
 char mLocale[kMaxNumOfCharsPerLocale];
};

#endif /* LOCALE_SETTINGS_TRAIT_SINK_H */
