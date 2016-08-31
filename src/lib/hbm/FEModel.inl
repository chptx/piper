
namespace piper {
    namespace hbm {

        template<class contT, class T>
        void FEModel::setComponent(contT* container, std::shared_ptr<T> component) {
            container->setEntity(component);
        }

        template<typename T, typename TT>
        void FEModel::parseIdXml(tinyxml2::XMLElement* element, IdRegistrator<T, TT>& registrator, FEModel* fem) {
            VId vidfe, vid;
            std::vector<std::string> vkey, vidstrvendor;

            tinyxml2::XMLElement* etlparse = element->FirstChildElement("idPiper");
            while (etlparse != nullptr) {
                parseValueCont(vid, etlparse);
                etlparse = etlparse->NextSiblingElement("idPiper");
            }

            etlparse = element->FirstChildElement("idFormat");
            while (etlparse != nullptr) {
                parseValueCont(vidfe, etlparse);
                etlparse = etlparse->NextSiblingElement("idFormat");
            }

            etlparse = element->FirstChildElement("key");
            while (etlparse != nullptr) {
                parseValueCont(vkey, etlparse);
                etlparse = etlparse->NextSiblingElement("key");
            }

            etlparse = element->FirstChildElement("NameFormat");
            while (etlparse != nullptr) {
                parseValueCont(vidstrvendor, etlparse);
                for (auto it = vidstrvendor.begin(); it != vidstrvendor.end(); ++it) {
                    if (*it == "none")
                        *it = "";
                }
                etlparse = etlparse->NextSiblingElement("NameFormat");
            }
            //
            VId::const_iterator itvidfe = vidfe.begin();
            std::vector<std::string>::const_iterator itvidstrvendor = vidstrvendor.begin();
            std::vector<std::string>::const_iterator itvkey = vkey.begin();

            for (auto it = vid.begin(); it != vid.end(); ++it) {
                if (*itvidfe == -1 )
                    registrator.registerId(fem->get<TT>(*it), *itvkey, IdKey(*itvidstrvendor));
                else
                    registrator.registerId(fem->get<TT>(*it), *itvkey, IdKey(*itvidfe));
                ++itvkey;
                ++itvidfe;
                ++itvidstrvendor;
            }

        }

    }
}

