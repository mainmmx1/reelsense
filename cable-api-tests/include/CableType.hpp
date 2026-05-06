#pragma once

#include <optional>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

using json = nlohmann::json;

struct Measurement {
  double value;
  std::string unit;
};

struct Currency {
  double value;
  std::string unit;
};

struct CustomerRef {
  std::string id;
  std::string code;
};

struct ManufacturerRef {
  std::string id;
  std::optional<std::string> name;
};

struct Diameter {
  std::optional<Measurement> published;
  std::optional<Measurement> actual;
};

struct Conductor {
  std::optional<int> number;
  std::optional<Measurement> size;
};

struct Insulation {
  std::optional<std::string> type;
  std::optional<std::string> shield;
  std::optional<std::string> jacket;
  std::optional<Measurement> thickness;
};

struct Weight {
  std::optional<Measurement> net;
  std::optional<Measurement> calculated;
};

struct Material {
  std::optional<double> aluminum;
  std::optional<double> copper;
  std::optional<Weight> weight;
};

struct Property {
  std::string name;
  json value;
};

struct CreateCableTypeRequest {
  std::string identifier;

  std::optional<std::string> catid;
  std::optional<CustomerRef> customer;
  std::optional<Currency> currentPrice;
  std::optional<Diameter> diameter;
  std::optional<Material> material;
  std::optional<Conductor> conductor;
  std::optional<Insulation> insulation;
  std::optional<Measurement> voltage;
  std::optional<Measurement> rotationFrequency;
  std::optional<ManufacturerRef> manufacturer;
  std::optional<std::vector<Property>> properties;

  std::optional<std::string> type;
  std::optional<std::string> specification;
  std::optional<std::string> description;
  std::optional<std::string> application;
  std::optional<double> airGap;
};

struct CableType {
  std::string id;
  std::string identifier;

  std::optional<std::string> catid;
  std::optional<CustomerRef> customer;
  std::optional<Currency> currentPrice;
  std::optional<Diameter> diameter;
  std::optional<Material> material;
  std::optional<Conductor> conductor;
  std::optional<Insulation> insulation;
  std::optional<Measurement> voltage;
  std::optional<Measurement> rotationFrequency;
  std::optional<ManufacturerRef> manufacturer;
  std::optional<std::vector<Property>> properties;

  std::optional<std::string> type;
  std::optional<std::string> specification;
  std::optional<std::string> description;
  std::optional<std::string> application;
  std::optional<double> airGap;
};

inline void to_json(json &j, const Measurement &m) {
  j = json{{"value", m.value}, {"unit", m.unit}};
}

inline void from_json(const json &j, Measurement &m) {
  j.at("value").get_to(m.value);
  j.at("unit").get_to(m.unit);
}

inline void to_json(json &j, const Currency &c) {
  j = json{{"value", c.value}, {"unit", c.unit}};
}

inline void from_json(const json &j, Currency &c) {
  j.at("value").get_to(c.value);
  j.at("unit").get_to(c.unit);
}

inline void to_json(json &j, const CustomerRef &c) {
  j = json{{"id", c.id}, {"code", c.code}};
}

inline void from_json(const json &j, CustomerRef &c) {
  j.at("id").get_to(c.id);
  j.at("code").get_to(c.code);
}

inline void to_json(json &j, const ManufacturerRef &m) {
  j = json{{"id", m.id}};

  if (m.name.has_value()) {
    j["name"] = m.name.value();
  }
}

inline void from_json(const json &j, ManufacturerRef &m) {
  j.at("id").get_to(m.id);

  if (j.contains("name") && !j.at("name").is_null()) {
    m.name = j.at("name").get<std::string>();
  }
}

inline void to_json(json &j, const Diameter &d) {
  j = json::object();

  if (d.published.has_value()) {
    j["published"] = d.published.value();
  }

  if (d.actual.has_value()) {
    j["actual"] = d.actual.value();
  }
}

inline void from_json(const json &j, Diameter &d) {
  if (j.contains("published") && !j.at("published").is_null()) {
    d.published = j.at("published").get<Measurement>();
  }

  if (j.contains("actual") && !j.at("actual").is_null()) {
    d.actual = j.at("actual").get<Measurement>();
  }
}

inline void to_json(json &j, const Conductor &c) {
  j = json::object();

  if (c.number.has_value()) {
    j["number"] = c.number.value();
  }

  if (c.size.has_value()) {
    j["size"] = c.size.value();
  }
}

inline void from_json(const json &j, Conductor &c) {
  if (j.contains("number") && !j.at("number").is_null()) {
    c.number = j.at("number").get<int>();
  }

  if (j.contains("size") && !j.at("size").is_null()) {
    c.size = j.at("size").get<Measurement>();
  }
}

inline void to_json(json &j, const Insulation &i) {
  j = json::object();

  if (i.type.has_value()) {
    j["type"] = i.type.value();
  }

  if (i.shield.has_value()) {
    j["shield"] = i.shield.value();
  }

  if (i.jacket.has_value()) {
    j["jacket"] = i.jacket.value();
  }

  if (i.thickness.has_value()) {
    j["thickness"] = i.thickness.value();
  }
}

inline void from_json(const json &j, Insulation &i) {
  if (j.contains("type") && !j.at("type").is_null()) {
    i.type = j.at("type").get<std::string>();
  }

  if (j.contains("shield") && !j.at("shield").is_null()) {
    i.shield = j.at("shield").get<std::string>();
  }

  if (j.contains("jacket") && !j.at("jacket").is_null()) {
    i.jacket = j.at("jacket").get<std::string>();
  }

  if (j.contains("thickness") && !j.at("thickness").is_null()) {
    i.thickness = j.at("thickness").get<Measurement>();
  }
}

inline void to_json(json &j, const Weight &w) {
  j = json::object();

  if (w.net.has_value()) {
    j["net"] = w.net.value();
  }

  if (w.calculated.has_value()) {
    j["calculated"] = w.calculated.value();
  }
}

inline void from_json(const json &j, Weight &w) {
  if (j.contains("net") && !j.at("net").is_null()) {
    w.net = j.at("net").get<Measurement>();
  }

  if (j.contains("calculated") && !j.at("calculated").is_null()) {
    w.calculated = j.at("calculated").get<Measurement>();
  }
}

inline void to_json(json &j, const Material &m) {
  j = json::object();

  if (m.aluminum.has_value()) {
    j["aluminum"] = m.aluminum.value();
  }

  if (m.copper.has_value()) {
    j["copper"] = m.copper.value();
  }

  if (m.weight.has_value()) {
    j["weight"] = m.weight.value();
  }
}

inline void from_json(const json &j, Material &m) {
  if (j.contains("aluminum") && !j.at("aluminum").is_null()) {
    m.aluminum = j.at("aluminum").get<double>();
  }

  if (j.contains("copper") && !j.at("copper").is_null()) {
    m.copper = j.at("copper").get<double>();
  }

  if (j.contains("weight") && !j.at("weight").is_null()) {
    m.weight = j.at("weight").get<Weight>();
  }
}

inline void to_json(json &j, const Property &p) {
  j = json{{"name", p.name}, {"value", p.value}};
}

inline void from_json(const json &j, Property &p) {
  j.at("name").get_to(p.name);
  p.value = j.at("value");
}

inline void to_json(json &j, const CreateCableTypeRequest &request) {
  j = json{{"identifier", request.identifier}};

  if (request.catid.has_value()) {
    j["catid"] = request.catid.value();
  }

  if (request.customer.has_value()) {
    j["customer"] = request.customer.value();
  }

  if (request.currentPrice.has_value()) {
    j["currentPrice"] = request.currentPrice.value();
  }

  if (request.diameter.has_value()) {
    j["diameter"] = request.diameter.value();
  }

  if (request.material.has_value()) {
    j["material"] = request.material.value();
  }

  if (request.conductor.has_value()) {
    j["conductor"] = request.conductor.value();
  }

  if (request.insulation.has_value()) {
    j["insulation"] = request.insulation.value();
  }

  if (request.voltage.has_value()) {
    j["voltage"] = request.voltage.value();
  }

  if (request.rotationFrequency.has_value()) {
    j["rotationFrequency"] = request.rotationFrequency.value();
  }

  if (request.manufacturer.has_value()) {
    j["manufacturer"] = request.manufacturer.value();
  }

  if (request.properties.has_value()) {
    j["properties"] = request.properties.value();
  }

  if (request.type.has_value()) {
    j["type"] = request.type.value();
  }

  if (request.specification.has_value()) {
    j["specification"] = request.specification.value();
  }

  if (request.description.has_value()) {
    j["description"] = request.description.value();
  }

  if (request.application.has_value()) {
    j["application"] = request.application.value();
  }

  if (request.airGap.has_value()) {
    j["airGap"] = request.airGap.value();
  }
}

inline void to_json(json &j, const CableType &c) {
  j = json{{"id", c.id}, {"identifier", c.identifier}};

  if (c.catid.has_value()) {
    j["catid"] = c.catid.value();
  }

  if (c.customer.has_value()) {
    j["customer"] = c.customer.value();
  }

  if (c.currentPrice.has_value()) {
    j["currentPrice"] = c.currentPrice.value();
  }

  if (c.diameter.has_value()) {
    j["diameter"] = c.diameter.value();
  }

  if (c.material.has_value()) {
    j["material"] = c.material.value();
  }

  if (c.conductor.has_value()) {
    j["conductor"] = c.conductor.value();
  }

  if (c.insulation.has_value()) {
    j["insulation"] = c.insulation.value();
  }

  if (c.voltage.has_value()) {
    j["voltage"] = c.voltage.value();
  }

  if (c.rotationFrequency.has_value()) {
    j["rotationFrequency"] = c.rotationFrequency.value();
  }

  if (c.manufacturer.has_value()) {
    j["manufacturer"] = c.manufacturer.value();
  }

  if (c.properties.has_value()) {
    j["properties"] = c.properties.value();
  }

  if (c.type.has_value()) {
    j["type"] = c.type.value();
  }

  if (c.specification.has_value()) {
    j["specification"] = c.specification.value();
  }

  if (c.description.has_value()) {
    j["description"] = c.description.value();
  }

  if (c.application.has_value()) {
    j["application"] = c.application.value();
  }

  if (c.airGap.has_value()) {
    j["airGap"] = c.airGap.value();
  }
}

inline void from_json(const json &j, CableType &c) {
  if (j.contains("id")) {
    j.at("id").get_to(c.id);
  }

  j.at("identifier").get_to(c.identifier);

  if (j.contains("catid") && !j.at("catid").is_null()) {
    c.catid = j.at("catid").get<std::string>();
  }

  if (j.contains("customer") && !j.at("customer").is_null()) {
    c.customer = j.at("customer").get<CustomerRef>();
  }

  if (j.contains("currentPrice") && !j.at("currentPrice").is_null()) {
    c.currentPrice = j.at("currentPrice").get<Currency>();
  }

  if (j.contains("diameter") && !j.at("diameter").is_null()) {
    c.diameter = j.at("diameter").get<Diameter>();
  }

  if (j.contains("material") && !j.at("material").is_null()) {
    c.material = j.at("material").get<Material>();
  }

  if (j.contains("conductor") && !j.at("conductor").is_null()) {
    c.conductor = j.at("conductor").get<Conductor>();
  }

  if (j.contains("insulation") && !j.at("insulation").is_null()) {
    c.insulation = j.at("insulation").get<Insulation>();
  }

  if (j.contains("voltage") && !j.at("voltage").is_null()) {
    c.voltage = j.at("voltage").get<Measurement>();
  }

  if (j.contains("rotationFrequency") && !j.at("rotationFrequency").is_null()) {
    c.rotationFrequency = j.at("rotationFrequency").get<Measurement>();
  }

  if (j.contains("manufacturer") && !j.at("manufacturer").is_null()) {
    c.manufacturer = j.at("manufacturer").get<ManufacturerRef>();
  }

  if (j.contains("properties") && !j.at("properties").is_null()) {
    c.properties = j.at("properties").get<std::vector<Property>>();
  }

  if (j.contains("type") && !j.at("type").is_null()) {
    c.type = j.at("type").get<std::string>();
  }

  if (j.contains("specification") && !j.at("specification").is_null()) {
    c.specification = j.at("specification").get<std::string>();
  }

  if (j.contains("description") && !j.at("description").is_null()) {
    c.description = j.at("description").get<std::string>();
  }

  if (j.contains("application") && !j.at("application").is_null()) {
    c.application = j.at("application").get<std::string>();
  }

  if (j.contains("airGap") && !j.at("airGap").is_null()) {
    c.airGap = j.at("airGap").get<double>();
  }
}