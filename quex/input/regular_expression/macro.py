
class MacroCall:
    def __init__(self, Name, ArgumentDb, SourceTxt):
        self.name        = Name
        self.argument_db = ArgumentDb
        self.source_txt  = SourceTxt

    def evaluate(self, ArgumentSettingDb, PatternDict):
        # backup variables that are overwritten by local parameters
        backup_dict = dict(
            (name, value)
            for name, value in PatternDict.iteritems()
            if name in self.argument_db
        )

        argument_setting_db = self.__get_argument_setting_db(ArgumentSettingDb)
        PatternDict.update(argument_setting_db)

        # Parse the regular expression
        result = regular_expression.parse(StringIO(self.source_txt),
                                          PatternDict=PatternDict,
                                          Name="expansion of '%s'" % self.name,
                                          AllowPreContextF=False,
                                          AllowPostContextF=False).extract_sm()

        # reset variables that have been temporarily overwritten
        for name in argument_setting_db:
            del PatternDict[name]
        PatternDict.update(backup_dict)

        return result

    def __get_argument_setting_db(self, ArgumentSettingDb):
        result = {}
        done_set = set()
        for name, entry in self.argument_db:
            if name not in ArgumentSettingDb:
                error.log(missing argument)
            arg_type, arg_default = entry
            value = ArgumentSettingDb[name]
            if not check_type(value, arg_type):
                error.log(wrong type)

            result[name] = value
            done_set.add(name)

        for name in ArgumentSettingDb:
            if name not in done_set:
                error.log(unknown argument 'name')

        return result

