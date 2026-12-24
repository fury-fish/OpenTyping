//Objective-C side that the settings window (Swift) uses

#import "AppDelegate.h"
#import "OpenTypingManager.h"

extern AppDelegate* appDelegate;
extern void OnSpellCheckingChanged(void);

//engine options, see document in Engine.h
extern int vSwitchKeyStatus;
extern int vCheckSpelling;
extern int vUseModernOrthography;
extern int vQuickTelex;
extern int vRestoreIfWrongSpelling;
extern int vFixRecommendBrowser;
extern int vUseMacro;
extern int vUseMacroInEnglishMode;
extern int vAutoCapsMacro;
extern int vSendKeyStepByStep;
extern int vUseSmartSwitchKey;
extern int vUpperCaseFirstChar;
extern int vTempOffSpelling;
extern int vAllowConsonantZFWJ;
extern int vQuickStartConsonant;
extern int vQuickEndConsonant;
extern int vRememberCode;
extern int vOtherLanguage;
extern int vTempOffOpenTyping;
extern int vAutoDetectLanguage;
extern int vShowIconOnDock;
extern int vFixChromiumBrowser;
extern int vPerformLayoutCompat;
