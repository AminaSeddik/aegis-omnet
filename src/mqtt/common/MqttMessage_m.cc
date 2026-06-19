//
// Generated file, do not edit! Created by opp_msgtool 6.3 from src/mqtt/common/MqttMessage.msg.
//

// Disable warnings about unused variables, empty switch stmts, etc:
#ifdef _MSC_VER
#  pragma warning(disable:4101)
#  pragma warning(disable:4065)
#endif

#if defined(__clang__)
#  pragma clang diagnostic ignored "-Wshadow"
#  pragma clang diagnostic ignored "-Wconversion"
#  pragma clang diagnostic ignored "-Wunused-parameter"
#  pragma clang diagnostic ignored "-Wc++98-compat"
#  pragma clang diagnostic ignored "-Wunreachable-code-break"
#  pragma clang diagnostic ignored "-Wold-style-cast"
#elif defined(__GNUC__)
#  pragma GCC diagnostic ignored "-Wshadow"
#  pragma GCC diagnostic ignored "-Wconversion"
#  pragma GCC diagnostic ignored "-Wunused-parameter"
#  pragma GCC diagnostic ignored "-Wold-style-cast"
#  pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
#  pragma GCC diagnostic ignored "-Wfloat-conversion"
#endif

#include <iostream>
#include <sstream>
#include <memory>
#include <type_traits>
#include "MqttMessage_m.h"

namespace omnetpp {

// Template pack/unpack rules. They are declared *after* a1l type-specific pack functions for multiple reasons.
// They are in the omnetpp namespace, to allow them to be found by argument-dependent lookup via the cCommBuffer argument

// Packing/unpacking an std::vector
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::vector<T,A>& v)
{
    int n = v.size();
    doParsimPacking(buffer, n);
    for (int i = 0; i < n; i++)
        doParsimPacking(buffer, v[i]);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::vector<T,A>& v)
{
    int n;
    doParsimUnpacking(buffer, n);
    v.resize(n);
    for (int i = 0; i < n; i++)
        doParsimUnpacking(buffer, v[i]);
}

// Packing/unpacking an std::list
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::list<T,A>& l)
{
    doParsimPacking(buffer, (int)l.size());
    for (typename std::list<T,A>::const_iterator it = l.begin(); it != l.end(); ++it)
        doParsimPacking(buffer, (T&)*it);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::list<T,A>& l)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        l.push_back(T());
        doParsimUnpacking(buffer, l.back());
    }
}

// Packing/unpacking an std::set
template<typename T, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::set<T,Tr,A>& s)
{
    doParsimPacking(buffer, (int)s.size());
    for (typename std::set<T,Tr,A>::const_iterator it = s.begin(); it != s.end(); ++it)
        doParsimPacking(buffer, *it);
}

template<typename T, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::set<T,Tr,A>& s)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        T x;
        doParsimUnpacking(buffer, x);
        s.insert(x);
    }
}

// Packing/unpacking an std::map
template<typename K, typename V, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::map<K,V,Tr,A>& m)
{
    doParsimPacking(buffer, (int)m.size());
    for (typename std::map<K,V,Tr,A>::const_iterator it = m.begin(); it != m.end(); ++it) {
        doParsimPacking(buffer, it->first);
        doParsimPacking(buffer, it->second);
    }
}

template<typename K, typename V, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::map<K,V,Tr,A>& m)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        K k; V v;
        doParsimUnpacking(buffer, k);
        doParsimUnpacking(buffer, v);
        m[k] = v;
    }
}

// Default pack/unpack function for arrays
template<typename T>
void doParsimArrayPacking(omnetpp::cCommBuffer *b, const T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimPacking(b, t[i]);
}

template<typename T>
void doParsimArrayUnpacking(omnetpp::cCommBuffer *b, T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimUnpacking(b, t[i]);
}

// Default rule to prevent compiler from choosing base class' doParsimPacking() function
template<typename T>
void doParsimPacking(omnetpp::cCommBuffer *, const T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimPacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

template<typename T>
void doParsimUnpacking(omnetpp::cCommBuffer *, T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimUnpacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

}  // namespace omnetpp

Register_Class(MqttMessage)

MqttMessage::MqttMessage(const char *name, short kind) : ::omnetpp::cPacket(name, kind)
{
}

MqttMessage::MqttMessage(const MqttMessage& other) : ::omnetpp::cPacket(other)
{
    copy(other);
}

MqttMessage::~MqttMessage()
{
}

MqttMessage& MqttMessage::operator=(const MqttMessage& other)
{
    if (this == &other) return *this;
    ::omnetpp::cPacket::operator=(other);
    copy(other);
    return *this;
}

void MqttMessage::copy(const MqttMessage& other)
{
    this->messageType = other.messageType;
}

void MqttMessage::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::omnetpp::cPacket::parsimPack(b);
    doParsimPacking(b,this->messageType);
}

void MqttMessage::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::omnetpp::cPacket::parsimUnpack(b);
    doParsimUnpacking(b,this->messageType);
}

int MqttMessage::getMessageType() const
{
    return this->messageType;
}

void MqttMessage::setMessageType(int messageType)
{
    this->messageType = messageType;
}

class MqttMessageDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_messageType,
    };
  public:
    MqttMessageDescriptor();
    virtual ~MqttMessageDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(MqttMessageDescriptor)

MqttMessageDescriptor::MqttMessageDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(MqttMessage)), "omnetpp::cPacket")
{
    propertyNames = nullptr;
}

MqttMessageDescriptor::~MqttMessageDescriptor()
{
    delete[] propertyNames;
}

bool MqttMessageDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<MqttMessage *>(obj)!=nullptr;
}

const char **MqttMessageDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *MqttMessageDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int MqttMessageDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 1+base->getFieldCount() : 1;
}

unsigned int MqttMessageDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_messageType
    };
    return (field >= 0 && field < 1) ? fieldTypeFlags[field] : 0;
}

const char *MqttMessageDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "messageType",
    };
    return (field >= 0 && field < 1) ? fieldNames[field] : nullptr;
}

int MqttMessageDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "messageType") == 0) return baseIndex + 0;
    return base ? base->findField(fieldName) : -1;
}

const char *MqttMessageDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_messageType
    };
    return (field >= 0 && field < 1) ? fieldTypeStrings[field] : nullptr;
}

const char **MqttMessageDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *MqttMessageDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int MqttMessageDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    MqttMessage *pp = omnetpp::fromAnyPtr<MqttMessage>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void MqttMessageDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttMessage *pp = omnetpp::fromAnyPtr<MqttMessage>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'MqttMessage'", field);
    }
}

const char *MqttMessageDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttMessage *pp = omnetpp::fromAnyPtr<MqttMessage>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string MqttMessageDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttMessage *pp = omnetpp::fromAnyPtr<MqttMessage>(object); (void)pp;
    switch (field) {
        case FIELD_messageType: return long2string(pp->getMessageType());
        default: return "";
    }
}

void MqttMessageDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttMessage *pp = omnetpp::fromAnyPtr<MqttMessage>(object); (void)pp;
    switch (field) {
        case FIELD_messageType: pp->setMessageType(string2long(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttMessage'", field);
    }
}

omnetpp::cValue MqttMessageDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    MqttMessage *pp = omnetpp::fromAnyPtr<MqttMessage>(object); (void)pp;
    switch (field) {
        case FIELD_messageType: return pp->getMessageType();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'MqttMessage' as cValue -- field index out of range?", field);
    }
}

void MqttMessageDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttMessage *pp = omnetpp::fromAnyPtr<MqttMessage>(object); (void)pp;
    switch (field) {
        case FIELD_messageType: pp->setMessageType(omnetpp::checked_int_cast<int>(value.intValue())); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttMessage'", field);
    }
}

const char *MqttMessageDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr MqttMessageDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    MqttMessage *pp = omnetpp::fromAnyPtr<MqttMessage>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void MqttMessageDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttMessage *pp = omnetpp::fromAnyPtr<MqttMessage>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttMessage'", field);
    }
}

Register_Class(MqttConnect)

MqttConnect::MqttConnect(const char *name, short kind) : ::MqttMessage(name, kind)
{
}

MqttConnect::MqttConnect(const MqttConnect& other) : ::MqttMessage(other)
{
    copy(other);
}

MqttConnect::~MqttConnect()
{
}

MqttConnect& MqttConnect::operator=(const MqttConnect& other)
{
    if (this == &other) return *this;
    ::MqttMessage::operator=(other);
    copy(other);
    return *this;
}

void MqttConnect::copy(const MqttConnect& other)
{
    this->clientId = other.clientId;
}

void MqttConnect::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::MqttMessage::parsimPack(b);
    doParsimPacking(b,this->clientId);
}

void MqttConnect::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::MqttMessage::parsimUnpack(b);
    doParsimUnpacking(b,this->clientId);
}

const char * MqttConnect::getClientId() const
{
    return this->clientId.c_str();
}

void MqttConnect::setClientId(const char * clientId)
{
    this->clientId = clientId;
}

class MqttConnectDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_clientId,
    };
  public:
    MqttConnectDescriptor();
    virtual ~MqttConnectDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(MqttConnectDescriptor)

MqttConnectDescriptor::MqttConnectDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(MqttConnect)), "MqttMessage")
{
    propertyNames = nullptr;
}

MqttConnectDescriptor::~MqttConnectDescriptor()
{
    delete[] propertyNames;
}

bool MqttConnectDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<MqttConnect *>(obj)!=nullptr;
}

const char **MqttConnectDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *MqttConnectDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int MqttConnectDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 1+base->getFieldCount() : 1;
}

unsigned int MqttConnectDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_clientId
    };
    return (field >= 0 && field < 1) ? fieldTypeFlags[field] : 0;
}

const char *MqttConnectDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "clientId",
    };
    return (field >= 0 && field < 1) ? fieldNames[field] : nullptr;
}

int MqttConnectDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "clientId") == 0) return baseIndex + 0;
    return base ? base->findField(fieldName) : -1;
}

const char *MqttConnectDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "string",    // FIELD_clientId
    };
    return (field >= 0 && field < 1) ? fieldTypeStrings[field] : nullptr;
}

const char **MqttConnectDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *MqttConnectDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int MqttConnectDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    MqttConnect *pp = omnetpp::fromAnyPtr<MqttConnect>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void MqttConnectDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttConnect *pp = omnetpp::fromAnyPtr<MqttConnect>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'MqttConnect'", field);
    }
}

const char *MqttConnectDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttConnect *pp = omnetpp::fromAnyPtr<MqttConnect>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string MqttConnectDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttConnect *pp = omnetpp::fromAnyPtr<MqttConnect>(object); (void)pp;
    switch (field) {
        case FIELD_clientId: return oppstring2string(pp->getClientId());
        default: return "";
    }
}

void MqttConnectDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttConnect *pp = omnetpp::fromAnyPtr<MqttConnect>(object); (void)pp;
    switch (field) {
        case FIELD_clientId: pp->setClientId((value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttConnect'", field);
    }
}

omnetpp::cValue MqttConnectDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    MqttConnect *pp = omnetpp::fromAnyPtr<MqttConnect>(object); (void)pp;
    switch (field) {
        case FIELD_clientId: return pp->getClientId();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'MqttConnect' as cValue -- field index out of range?", field);
    }
}

void MqttConnectDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttConnect *pp = omnetpp::fromAnyPtr<MqttConnect>(object); (void)pp;
    switch (field) {
        case FIELD_clientId: pp->setClientId(value.stringValue()); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttConnect'", field);
    }
}

const char *MqttConnectDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr MqttConnectDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    MqttConnect *pp = omnetpp::fromAnyPtr<MqttConnect>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void MqttConnectDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttConnect *pp = omnetpp::fromAnyPtr<MqttConnect>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttConnect'", field);
    }
}

Register_Class(MqttConnack)

MqttConnack::MqttConnack(const char *name, short kind) : ::MqttMessage(name, kind)
{
}

MqttConnack::MqttConnack(const MqttConnack& other) : ::MqttMessage(other)
{
    copy(other);
}

MqttConnack::~MqttConnack()
{
}

MqttConnack& MqttConnack::operator=(const MqttConnack& other)
{
    if (this == &other) return *this;
    ::MqttMessage::operator=(other);
    copy(other);
    return *this;
}

void MqttConnack::copy(const MqttConnack& other)
{
    this->success = other.success;
}

void MqttConnack::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::MqttMessage::parsimPack(b);
    doParsimPacking(b,this->success);
}

void MqttConnack::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::MqttMessage::parsimUnpack(b);
    doParsimUnpacking(b,this->success);
}

bool MqttConnack::getSuccess() const
{
    return this->success;
}

void MqttConnack::setSuccess(bool success)
{
    this->success = success;
}

class MqttConnackDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_success,
    };
  public:
    MqttConnackDescriptor();
    virtual ~MqttConnackDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(MqttConnackDescriptor)

MqttConnackDescriptor::MqttConnackDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(MqttConnack)), "MqttMessage")
{
    propertyNames = nullptr;
}

MqttConnackDescriptor::~MqttConnackDescriptor()
{
    delete[] propertyNames;
}

bool MqttConnackDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<MqttConnack *>(obj)!=nullptr;
}

const char **MqttConnackDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *MqttConnackDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int MqttConnackDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 1+base->getFieldCount() : 1;
}

unsigned int MqttConnackDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_success
    };
    return (field >= 0 && field < 1) ? fieldTypeFlags[field] : 0;
}

const char *MqttConnackDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "success",
    };
    return (field >= 0 && field < 1) ? fieldNames[field] : nullptr;
}

int MqttConnackDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "success") == 0) return baseIndex + 0;
    return base ? base->findField(fieldName) : -1;
}

const char *MqttConnackDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "bool",    // FIELD_success
    };
    return (field >= 0 && field < 1) ? fieldTypeStrings[field] : nullptr;
}

const char **MqttConnackDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *MqttConnackDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int MqttConnackDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    MqttConnack *pp = omnetpp::fromAnyPtr<MqttConnack>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void MqttConnackDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttConnack *pp = omnetpp::fromAnyPtr<MqttConnack>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'MqttConnack'", field);
    }
}

const char *MqttConnackDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttConnack *pp = omnetpp::fromAnyPtr<MqttConnack>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string MqttConnackDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttConnack *pp = omnetpp::fromAnyPtr<MqttConnack>(object); (void)pp;
    switch (field) {
        case FIELD_success: return bool2string(pp->getSuccess());
        default: return "";
    }
}

void MqttConnackDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttConnack *pp = omnetpp::fromAnyPtr<MqttConnack>(object); (void)pp;
    switch (field) {
        case FIELD_success: pp->setSuccess(string2bool(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttConnack'", field);
    }
}

omnetpp::cValue MqttConnackDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    MqttConnack *pp = omnetpp::fromAnyPtr<MqttConnack>(object); (void)pp;
    switch (field) {
        case FIELD_success: return pp->getSuccess();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'MqttConnack' as cValue -- field index out of range?", field);
    }
}

void MqttConnackDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttConnack *pp = omnetpp::fromAnyPtr<MqttConnack>(object); (void)pp;
    switch (field) {
        case FIELD_success: pp->setSuccess(value.boolValue()); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttConnack'", field);
    }
}

const char *MqttConnackDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr MqttConnackDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    MqttConnack *pp = omnetpp::fromAnyPtr<MqttConnack>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void MqttConnackDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttConnack *pp = omnetpp::fromAnyPtr<MqttConnack>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttConnack'", field);
    }
}

Register_Class(MqttPublish)

MqttPublish::MqttPublish(const char *name, short kind) : ::MqttMessage(name, kind)
{
}

MqttPublish::MqttPublish(const MqttPublish& other) : ::MqttMessage(other)
{
    copy(other);
}

MqttPublish::~MqttPublish()
{
}

MqttPublish& MqttPublish::operator=(const MqttPublish& other)
{
    if (this == &other) return *this;
    ::MqttMessage::operator=(other);
    copy(other);
    return *this;
}

void MqttPublish::copy(const MqttPublish& other)
{
    this->topic = other.topic;
    this->payload = other.payload;
    this->qos = other.qos;
    this->packetId = other.packetId;
    this->retain = other.retain;
}

void MqttPublish::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::MqttMessage::parsimPack(b);
    doParsimPacking(b,this->topic);
    doParsimPacking(b,this->payload);
    doParsimPacking(b,this->qos);
    doParsimPacking(b,this->packetId);
    doParsimPacking(b,this->retain);
}

void MqttPublish::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::MqttMessage::parsimUnpack(b);
    doParsimUnpacking(b,this->topic);
    doParsimUnpacking(b,this->payload);
    doParsimUnpacking(b,this->qos);
    doParsimUnpacking(b,this->packetId);
    doParsimUnpacking(b,this->retain);
}

const char * MqttPublish::getTopic() const
{
    return this->topic.c_str();
}

void MqttPublish::setTopic(const char * topic)
{
    this->topic = topic;
}

const char * MqttPublish::getPayload() const
{
    return this->payload.c_str();
}

void MqttPublish::setPayload(const char * payload)
{
    this->payload = payload;
}

int MqttPublish::getQos() const
{
    return this->qos;
}

void MqttPublish::setQos(int qos)
{
    this->qos = qos;
}

int MqttPublish::getPacketId() const
{
    return this->packetId;
}

void MqttPublish::setPacketId(int packetId)
{
    this->packetId = packetId;
}

bool MqttPublish::getRetain() const
{
    return this->retain;
}

void MqttPublish::setRetain(bool retain)
{
    this->retain = retain;
}

class MqttPublishDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_topic,
        FIELD_payload,
        FIELD_qos,
        FIELD_packetId,
        FIELD_retain,
    };
  public:
    MqttPublishDescriptor();
    virtual ~MqttPublishDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(MqttPublishDescriptor)

MqttPublishDescriptor::MqttPublishDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(MqttPublish)), "MqttMessage")
{
    propertyNames = nullptr;
}

MqttPublishDescriptor::~MqttPublishDescriptor()
{
    delete[] propertyNames;
}

bool MqttPublishDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<MqttPublish *>(obj)!=nullptr;
}

const char **MqttPublishDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *MqttPublishDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int MqttPublishDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 5+base->getFieldCount() : 5;
}

unsigned int MqttPublishDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_topic
        FD_ISEDITABLE,    // FIELD_payload
        FD_ISEDITABLE,    // FIELD_qos
        FD_ISEDITABLE,    // FIELD_packetId
        FD_ISEDITABLE,    // FIELD_retain
    };
    return (field >= 0 && field < 5) ? fieldTypeFlags[field] : 0;
}

const char *MqttPublishDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "topic",
        "payload",
        "qos",
        "packetId",
        "retain",
    };
    return (field >= 0 && field < 5) ? fieldNames[field] : nullptr;
}

int MqttPublishDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "topic") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "payload") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "qos") == 0) return baseIndex + 2;
    if (strcmp(fieldName, "packetId") == 0) return baseIndex + 3;
    if (strcmp(fieldName, "retain") == 0) return baseIndex + 4;
    return base ? base->findField(fieldName) : -1;
}

const char *MqttPublishDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "string",    // FIELD_topic
        "string",    // FIELD_payload
        "int",    // FIELD_qos
        "int",    // FIELD_packetId
        "bool",    // FIELD_retain
    };
    return (field >= 0 && field < 5) ? fieldTypeStrings[field] : nullptr;
}

const char **MqttPublishDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *MqttPublishDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int MqttPublishDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    MqttPublish *pp = omnetpp::fromAnyPtr<MqttPublish>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void MqttPublishDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPublish *pp = omnetpp::fromAnyPtr<MqttPublish>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'MqttPublish'", field);
    }
}

const char *MqttPublishDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPublish *pp = omnetpp::fromAnyPtr<MqttPublish>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string MqttPublishDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPublish *pp = omnetpp::fromAnyPtr<MqttPublish>(object); (void)pp;
    switch (field) {
        case FIELD_topic: return oppstring2string(pp->getTopic());
        case FIELD_payload: return oppstring2string(pp->getPayload());
        case FIELD_qos: return long2string(pp->getQos());
        case FIELD_packetId: return long2string(pp->getPacketId());
        case FIELD_retain: return bool2string(pp->getRetain());
        default: return "";
    }
}

void MqttPublishDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPublish *pp = omnetpp::fromAnyPtr<MqttPublish>(object); (void)pp;
    switch (field) {
        case FIELD_topic: pp->setTopic((value)); break;
        case FIELD_payload: pp->setPayload((value)); break;
        case FIELD_qos: pp->setQos(string2long(value)); break;
        case FIELD_packetId: pp->setPacketId(string2long(value)); break;
        case FIELD_retain: pp->setRetain(string2bool(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPublish'", field);
    }
}

omnetpp::cValue MqttPublishDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPublish *pp = omnetpp::fromAnyPtr<MqttPublish>(object); (void)pp;
    switch (field) {
        case FIELD_topic: return pp->getTopic();
        case FIELD_payload: return pp->getPayload();
        case FIELD_qos: return pp->getQos();
        case FIELD_packetId: return pp->getPacketId();
        case FIELD_retain: return pp->getRetain();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'MqttPublish' as cValue -- field index out of range?", field);
    }
}

void MqttPublishDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPublish *pp = omnetpp::fromAnyPtr<MqttPublish>(object); (void)pp;
    switch (field) {
        case FIELD_topic: pp->setTopic(value.stringValue()); break;
        case FIELD_payload: pp->setPayload(value.stringValue()); break;
        case FIELD_qos: pp->setQos(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_packetId: pp->setPacketId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_retain: pp->setRetain(value.boolValue()); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPublish'", field);
    }
}

const char *MqttPublishDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr MqttPublishDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    MqttPublish *pp = omnetpp::fromAnyPtr<MqttPublish>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void MqttPublishDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPublish *pp = omnetpp::fromAnyPtr<MqttPublish>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPublish'", field);
    }
}

Register_Class(MqttSubscribe)

MqttSubscribe::MqttSubscribe(const char *name, short kind) : ::MqttMessage(name, kind)
{
}

MqttSubscribe::MqttSubscribe(const MqttSubscribe& other) : ::MqttMessage(other)
{
    copy(other);
}

MqttSubscribe::~MqttSubscribe()
{
}

MqttSubscribe& MqttSubscribe::operator=(const MqttSubscribe& other)
{
    if (this == &other) return *this;
    ::MqttMessage::operator=(other);
    copy(other);
    return *this;
}

void MqttSubscribe::copy(const MqttSubscribe& other)
{
    this->packetId = other.packetId;
    this->topic = other.topic;
    this->qos = other.qos;
}

void MqttSubscribe::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::MqttMessage::parsimPack(b);
    doParsimPacking(b,this->packetId);
    doParsimPacking(b,this->topic);
    doParsimPacking(b,this->qos);
}

void MqttSubscribe::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::MqttMessage::parsimUnpack(b);
    doParsimUnpacking(b,this->packetId);
    doParsimUnpacking(b,this->topic);
    doParsimUnpacking(b,this->qos);
}

int MqttSubscribe::getPacketId() const
{
    return this->packetId;
}

void MqttSubscribe::setPacketId(int packetId)
{
    this->packetId = packetId;
}

const char * MqttSubscribe::getTopic() const
{
    return this->topic.c_str();
}

void MqttSubscribe::setTopic(const char * topic)
{
    this->topic = topic;
}

int MqttSubscribe::getQos() const
{
    return this->qos;
}

void MqttSubscribe::setQos(int qos)
{
    this->qos = qos;
}

class MqttSubscribeDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_packetId,
        FIELD_topic,
        FIELD_qos,
    };
  public:
    MqttSubscribeDescriptor();
    virtual ~MqttSubscribeDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(MqttSubscribeDescriptor)

MqttSubscribeDescriptor::MqttSubscribeDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(MqttSubscribe)), "MqttMessage")
{
    propertyNames = nullptr;
}

MqttSubscribeDescriptor::~MqttSubscribeDescriptor()
{
    delete[] propertyNames;
}

bool MqttSubscribeDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<MqttSubscribe *>(obj)!=nullptr;
}

const char **MqttSubscribeDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *MqttSubscribeDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int MqttSubscribeDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 3+base->getFieldCount() : 3;
}

unsigned int MqttSubscribeDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_packetId
        FD_ISEDITABLE,    // FIELD_topic
        FD_ISEDITABLE,    // FIELD_qos
    };
    return (field >= 0 && field < 3) ? fieldTypeFlags[field] : 0;
}

const char *MqttSubscribeDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "packetId",
        "topic",
        "qos",
    };
    return (field >= 0 && field < 3) ? fieldNames[field] : nullptr;
}

int MqttSubscribeDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "packetId") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "topic") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "qos") == 0) return baseIndex + 2;
    return base ? base->findField(fieldName) : -1;
}

const char *MqttSubscribeDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_packetId
        "string",    // FIELD_topic
        "int",    // FIELD_qos
    };
    return (field >= 0 && field < 3) ? fieldTypeStrings[field] : nullptr;
}

const char **MqttSubscribeDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *MqttSubscribeDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int MqttSubscribeDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    MqttSubscribe *pp = omnetpp::fromAnyPtr<MqttSubscribe>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void MqttSubscribeDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttSubscribe *pp = omnetpp::fromAnyPtr<MqttSubscribe>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'MqttSubscribe'", field);
    }
}

const char *MqttSubscribeDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttSubscribe *pp = omnetpp::fromAnyPtr<MqttSubscribe>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string MqttSubscribeDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttSubscribe *pp = omnetpp::fromAnyPtr<MqttSubscribe>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: return long2string(pp->getPacketId());
        case FIELD_topic: return oppstring2string(pp->getTopic());
        case FIELD_qos: return long2string(pp->getQos());
        default: return "";
    }
}

void MqttSubscribeDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttSubscribe *pp = omnetpp::fromAnyPtr<MqttSubscribe>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: pp->setPacketId(string2long(value)); break;
        case FIELD_topic: pp->setTopic((value)); break;
        case FIELD_qos: pp->setQos(string2long(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttSubscribe'", field);
    }
}

omnetpp::cValue MqttSubscribeDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    MqttSubscribe *pp = omnetpp::fromAnyPtr<MqttSubscribe>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: return pp->getPacketId();
        case FIELD_topic: return pp->getTopic();
        case FIELD_qos: return pp->getQos();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'MqttSubscribe' as cValue -- field index out of range?", field);
    }
}

void MqttSubscribeDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttSubscribe *pp = omnetpp::fromAnyPtr<MqttSubscribe>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: pp->setPacketId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_topic: pp->setTopic(value.stringValue()); break;
        case FIELD_qos: pp->setQos(omnetpp::checked_int_cast<int>(value.intValue())); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttSubscribe'", field);
    }
}

const char *MqttSubscribeDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr MqttSubscribeDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    MqttSubscribe *pp = omnetpp::fromAnyPtr<MqttSubscribe>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void MqttSubscribeDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttSubscribe *pp = omnetpp::fromAnyPtr<MqttSubscribe>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttSubscribe'", field);
    }
}

Register_Class(MqttSuback)

MqttSuback::MqttSuback(const char *name, short kind) : ::MqttMessage(name, kind)
{
}

MqttSuback::MqttSuback(const MqttSuback& other) : ::MqttMessage(other)
{
    copy(other);
}

MqttSuback::~MqttSuback()
{
}

MqttSuback& MqttSuback::operator=(const MqttSuback& other)
{
    if (this == &other) return *this;
    ::MqttMessage::operator=(other);
    copy(other);
    return *this;
}

void MqttSuback::copy(const MqttSuback& other)
{
    this->packetId = other.packetId;
    this->returnCode = other.returnCode;
}

void MqttSuback::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::MqttMessage::parsimPack(b);
    doParsimPacking(b,this->packetId);
    doParsimPacking(b,this->returnCode);
}

void MqttSuback::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::MqttMessage::parsimUnpack(b);
    doParsimUnpacking(b,this->packetId);
    doParsimUnpacking(b,this->returnCode);
}

int MqttSuback::getPacketId() const
{
    return this->packetId;
}

void MqttSuback::setPacketId(int packetId)
{
    this->packetId = packetId;
}

int MqttSuback::getReturnCode() const
{
    return this->returnCode;
}

void MqttSuback::setReturnCode(int returnCode)
{
    this->returnCode = returnCode;
}

class MqttSubackDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_packetId,
        FIELD_returnCode,
    };
  public:
    MqttSubackDescriptor();
    virtual ~MqttSubackDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(MqttSubackDescriptor)

MqttSubackDescriptor::MqttSubackDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(MqttSuback)), "MqttMessage")
{
    propertyNames = nullptr;
}

MqttSubackDescriptor::~MqttSubackDescriptor()
{
    delete[] propertyNames;
}

bool MqttSubackDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<MqttSuback *>(obj)!=nullptr;
}

const char **MqttSubackDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *MqttSubackDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int MqttSubackDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 2+base->getFieldCount() : 2;
}

unsigned int MqttSubackDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_packetId
        FD_ISEDITABLE,    // FIELD_returnCode
    };
    return (field >= 0 && field < 2) ? fieldTypeFlags[field] : 0;
}

const char *MqttSubackDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "packetId",
        "returnCode",
    };
    return (field >= 0 && field < 2) ? fieldNames[field] : nullptr;
}

int MqttSubackDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "packetId") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "returnCode") == 0) return baseIndex + 1;
    return base ? base->findField(fieldName) : -1;
}

const char *MqttSubackDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_packetId
        "int",    // FIELD_returnCode
    };
    return (field >= 0 && field < 2) ? fieldTypeStrings[field] : nullptr;
}

const char **MqttSubackDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *MqttSubackDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int MqttSubackDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    MqttSuback *pp = omnetpp::fromAnyPtr<MqttSuback>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void MqttSubackDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttSuback *pp = omnetpp::fromAnyPtr<MqttSuback>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'MqttSuback'", field);
    }
}

const char *MqttSubackDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttSuback *pp = omnetpp::fromAnyPtr<MqttSuback>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string MqttSubackDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttSuback *pp = omnetpp::fromAnyPtr<MqttSuback>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: return long2string(pp->getPacketId());
        case FIELD_returnCode: return long2string(pp->getReturnCode());
        default: return "";
    }
}

void MqttSubackDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttSuback *pp = omnetpp::fromAnyPtr<MqttSuback>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: pp->setPacketId(string2long(value)); break;
        case FIELD_returnCode: pp->setReturnCode(string2long(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttSuback'", field);
    }
}

omnetpp::cValue MqttSubackDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    MqttSuback *pp = omnetpp::fromAnyPtr<MqttSuback>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: return pp->getPacketId();
        case FIELD_returnCode: return pp->getReturnCode();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'MqttSuback' as cValue -- field index out of range?", field);
    }
}

void MqttSubackDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttSuback *pp = omnetpp::fromAnyPtr<MqttSuback>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: pp->setPacketId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_returnCode: pp->setReturnCode(omnetpp::checked_int_cast<int>(value.intValue())); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttSuback'", field);
    }
}

const char *MqttSubackDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr MqttSubackDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    MqttSuback *pp = omnetpp::fromAnyPtr<MqttSuback>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void MqttSubackDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttSuback *pp = omnetpp::fromAnyPtr<MqttSuback>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttSuback'", field);
    }
}

Register_Class(MqttPuback)

MqttPuback::MqttPuback(const char *name, short kind) : ::MqttMessage(name, kind)
{
}

MqttPuback::MqttPuback(const MqttPuback& other) : ::MqttMessage(other)
{
    copy(other);
}

MqttPuback::~MqttPuback()
{
}

MqttPuback& MqttPuback::operator=(const MqttPuback& other)
{
    if (this == &other) return *this;
    ::MqttMessage::operator=(other);
    copy(other);
    return *this;
}

void MqttPuback::copy(const MqttPuback& other)
{
    this->packetId = other.packetId;
}

void MqttPuback::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::MqttMessage::parsimPack(b);
    doParsimPacking(b,this->packetId);
}

void MqttPuback::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::MqttMessage::parsimUnpack(b);
    doParsimUnpacking(b,this->packetId);
}

int MqttPuback::getPacketId() const
{
    return this->packetId;
}

void MqttPuback::setPacketId(int packetId)
{
    this->packetId = packetId;
}

class MqttPubackDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_packetId,
    };
  public:
    MqttPubackDescriptor();
    virtual ~MqttPubackDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(MqttPubackDescriptor)

MqttPubackDescriptor::MqttPubackDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(MqttPuback)), "MqttMessage")
{
    propertyNames = nullptr;
}

MqttPubackDescriptor::~MqttPubackDescriptor()
{
    delete[] propertyNames;
}

bool MqttPubackDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<MqttPuback *>(obj)!=nullptr;
}

const char **MqttPubackDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *MqttPubackDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int MqttPubackDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 1+base->getFieldCount() : 1;
}

unsigned int MqttPubackDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_packetId
    };
    return (field >= 0 && field < 1) ? fieldTypeFlags[field] : 0;
}

const char *MqttPubackDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "packetId",
    };
    return (field >= 0 && field < 1) ? fieldNames[field] : nullptr;
}

int MqttPubackDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "packetId") == 0) return baseIndex + 0;
    return base ? base->findField(fieldName) : -1;
}

const char *MqttPubackDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_packetId
    };
    return (field >= 0 && field < 1) ? fieldTypeStrings[field] : nullptr;
}

const char **MqttPubackDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *MqttPubackDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int MqttPubackDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    MqttPuback *pp = omnetpp::fromAnyPtr<MqttPuback>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void MqttPubackDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPuback *pp = omnetpp::fromAnyPtr<MqttPuback>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'MqttPuback'", field);
    }
}

const char *MqttPubackDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPuback *pp = omnetpp::fromAnyPtr<MqttPuback>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string MqttPubackDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPuback *pp = omnetpp::fromAnyPtr<MqttPuback>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: return long2string(pp->getPacketId());
        default: return "";
    }
}

void MqttPubackDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPuback *pp = omnetpp::fromAnyPtr<MqttPuback>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: pp->setPacketId(string2long(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPuback'", field);
    }
}

omnetpp::cValue MqttPubackDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPuback *pp = omnetpp::fromAnyPtr<MqttPuback>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: return pp->getPacketId();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'MqttPuback' as cValue -- field index out of range?", field);
    }
}

void MqttPubackDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPuback *pp = omnetpp::fromAnyPtr<MqttPuback>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: pp->setPacketId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPuback'", field);
    }
}

const char *MqttPubackDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr MqttPubackDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    MqttPuback *pp = omnetpp::fromAnyPtr<MqttPuback>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void MqttPubackDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPuback *pp = omnetpp::fromAnyPtr<MqttPuback>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPuback'", field);
    }
}

Register_Class(MqttPubrec)

MqttPubrec::MqttPubrec(const char *name, short kind) : ::MqttMessage(name, kind)
{
}

MqttPubrec::MqttPubrec(const MqttPubrec& other) : ::MqttMessage(other)
{
    copy(other);
}

MqttPubrec::~MqttPubrec()
{
}

MqttPubrec& MqttPubrec::operator=(const MqttPubrec& other)
{
    if (this == &other) return *this;
    ::MqttMessage::operator=(other);
    copy(other);
    return *this;
}

void MqttPubrec::copy(const MqttPubrec& other)
{
    this->packetId = other.packetId;
}

void MqttPubrec::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::MqttMessage::parsimPack(b);
    doParsimPacking(b,this->packetId);
}

void MqttPubrec::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::MqttMessage::parsimUnpack(b);
    doParsimUnpacking(b,this->packetId);
}

int MqttPubrec::getPacketId() const
{
    return this->packetId;
}

void MqttPubrec::setPacketId(int packetId)
{
    this->packetId = packetId;
}

class MqttPubrecDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_packetId,
    };
  public:
    MqttPubrecDescriptor();
    virtual ~MqttPubrecDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(MqttPubrecDescriptor)

MqttPubrecDescriptor::MqttPubrecDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(MqttPubrec)), "MqttMessage")
{
    propertyNames = nullptr;
}

MqttPubrecDescriptor::~MqttPubrecDescriptor()
{
    delete[] propertyNames;
}

bool MqttPubrecDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<MqttPubrec *>(obj)!=nullptr;
}

const char **MqttPubrecDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *MqttPubrecDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int MqttPubrecDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 1+base->getFieldCount() : 1;
}

unsigned int MqttPubrecDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_packetId
    };
    return (field >= 0 && field < 1) ? fieldTypeFlags[field] : 0;
}

const char *MqttPubrecDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "packetId",
    };
    return (field >= 0 && field < 1) ? fieldNames[field] : nullptr;
}

int MqttPubrecDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "packetId") == 0) return baseIndex + 0;
    return base ? base->findField(fieldName) : -1;
}

const char *MqttPubrecDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_packetId
    };
    return (field >= 0 && field < 1) ? fieldTypeStrings[field] : nullptr;
}

const char **MqttPubrecDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *MqttPubrecDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int MqttPubrecDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    MqttPubrec *pp = omnetpp::fromAnyPtr<MqttPubrec>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void MqttPubrecDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPubrec *pp = omnetpp::fromAnyPtr<MqttPubrec>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'MqttPubrec'", field);
    }
}

const char *MqttPubrecDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPubrec *pp = omnetpp::fromAnyPtr<MqttPubrec>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string MqttPubrecDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPubrec *pp = omnetpp::fromAnyPtr<MqttPubrec>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: return long2string(pp->getPacketId());
        default: return "";
    }
}

void MqttPubrecDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPubrec *pp = omnetpp::fromAnyPtr<MqttPubrec>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: pp->setPacketId(string2long(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPubrec'", field);
    }
}

omnetpp::cValue MqttPubrecDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPubrec *pp = omnetpp::fromAnyPtr<MqttPubrec>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: return pp->getPacketId();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'MqttPubrec' as cValue -- field index out of range?", field);
    }
}

void MqttPubrecDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPubrec *pp = omnetpp::fromAnyPtr<MqttPubrec>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: pp->setPacketId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPubrec'", field);
    }
}

const char *MqttPubrecDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr MqttPubrecDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    MqttPubrec *pp = omnetpp::fromAnyPtr<MqttPubrec>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void MqttPubrecDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPubrec *pp = omnetpp::fromAnyPtr<MqttPubrec>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPubrec'", field);
    }
}

Register_Class(MqttPubrel)

MqttPubrel::MqttPubrel(const char *name, short kind) : ::MqttMessage(name, kind)
{
}

MqttPubrel::MqttPubrel(const MqttPubrel& other) : ::MqttMessage(other)
{
    copy(other);
}

MqttPubrel::~MqttPubrel()
{
}

MqttPubrel& MqttPubrel::operator=(const MqttPubrel& other)
{
    if (this == &other) return *this;
    ::MqttMessage::operator=(other);
    copy(other);
    return *this;
}

void MqttPubrel::copy(const MqttPubrel& other)
{
    this->packetId = other.packetId;
}

void MqttPubrel::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::MqttMessage::parsimPack(b);
    doParsimPacking(b,this->packetId);
}

void MqttPubrel::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::MqttMessage::parsimUnpack(b);
    doParsimUnpacking(b,this->packetId);
}

int MqttPubrel::getPacketId() const
{
    return this->packetId;
}

void MqttPubrel::setPacketId(int packetId)
{
    this->packetId = packetId;
}

class MqttPubrelDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_packetId,
    };
  public:
    MqttPubrelDescriptor();
    virtual ~MqttPubrelDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(MqttPubrelDescriptor)

MqttPubrelDescriptor::MqttPubrelDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(MqttPubrel)), "MqttMessage")
{
    propertyNames = nullptr;
}

MqttPubrelDescriptor::~MqttPubrelDescriptor()
{
    delete[] propertyNames;
}

bool MqttPubrelDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<MqttPubrel *>(obj)!=nullptr;
}

const char **MqttPubrelDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *MqttPubrelDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int MqttPubrelDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 1+base->getFieldCount() : 1;
}

unsigned int MqttPubrelDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_packetId
    };
    return (field >= 0 && field < 1) ? fieldTypeFlags[field] : 0;
}

const char *MqttPubrelDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "packetId",
    };
    return (field >= 0 && field < 1) ? fieldNames[field] : nullptr;
}

int MqttPubrelDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "packetId") == 0) return baseIndex + 0;
    return base ? base->findField(fieldName) : -1;
}

const char *MqttPubrelDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_packetId
    };
    return (field >= 0 && field < 1) ? fieldTypeStrings[field] : nullptr;
}

const char **MqttPubrelDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *MqttPubrelDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int MqttPubrelDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    MqttPubrel *pp = omnetpp::fromAnyPtr<MqttPubrel>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void MqttPubrelDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPubrel *pp = omnetpp::fromAnyPtr<MqttPubrel>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'MqttPubrel'", field);
    }
}

const char *MqttPubrelDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPubrel *pp = omnetpp::fromAnyPtr<MqttPubrel>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string MqttPubrelDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPubrel *pp = omnetpp::fromAnyPtr<MqttPubrel>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: return long2string(pp->getPacketId());
        default: return "";
    }
}

void MqttPubrelDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPubrel *pp = omnetpp::fromAnyPtr<MqttPubrel>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: pp->setPacketId(string2long(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPubrel'", field);
    }
}

omnetpp::cValue MqttPubrelDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPubrel *pp = omnetpp::fromAnyPtr<MqttPubrel>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: return pp->getPacketId();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'MqttPubrel' as cValue -- field index out of range?", field);
    }
}

void MqttPubrelDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPubrel *pp = omnetpp::fromAnyPtr<MqttPubrel>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: pp->setPacketId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPubrel'", field);
    }
}

const char *MqttPubrelDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr MqttPubrelDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    MqttPubrel *pp = omnetpp::fromAnyPtr<MqttPubrel>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void MqttPubrelDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPubrel *pp = omnetpp::fromAnyPtr<MqttPubrel>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPubrel'", field);
    }
}

Register_Class(MqttPubcomp)

MqttPubcomp::MqttPubcomp(const char *name, short kind) : ::MqttMessage(name, kind)
{
}

MqttPubcomp::MqttPubcomp(const MqttPubcomp& other) : ::MqttMessage(other)
{
    copy(other);
}

MqttPubcomp::~MqttPubcomp()
{
}

MqttPubcomp& MqttPubcomp::operator=(const MqttPubcomp& other)
{
    if (this == &other) return *this;
    ::MqttMessage::operator=(other);
    copy(other);
    return *this;
}

void MqttPubcomp::copy(const MqttPubcomp& other)
{
    this->packetId = other.packetId;
}

void MqttPubcomp::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::MqttMessage::parsimPack(b);
    doParsimPacking(b,this->packetId);
}

void MqttPubcomp::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::MqttMessage::parsimUnpack(b);
    doParsimUnpacking(b,this->packetId);
}

int MqttPubcomp::getPacketId() const
{
    return this->packetId;
}

void MqttPubcomp::setPacketId(int packetId)
{
    this->packetId = packetId;
}

class MqttPubcompDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_packetId,
    };
  public:
    MqttPubcompDescriptor();
    virtual ~MqttPubcompDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(MqttPubcompDescriptor)

MqttPubcompDescriptor::MqttPubcompDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(MqttPubcomp)), "MqttMessage")
{
    propertyNames = nullptr;
}

MqttPubcompDescriptor::~MqttPubcompDescriptor()
{
    delete[] propertyNames;
}

bool MqttPubcompDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<MqttPubcomp *>(obj)!=nullptr;
}

const char **MqttPubcompDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *MqttPubcompDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int MqttPubcompDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 1+base->getFieldCount() : 1;
}

unsigned int MqttPubcompDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_packetId
    };
    return (field >= 0 && field < 1) ? fieldTypeFlags[field] : 0;
}

const char *MqttPubcompDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "packetId",
    };
    return (field >= 0 && field < 1) ? fieldNames[field] : nullptr;
}

int MqttPubcompDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "packetId") == 0) return baseIndex + 0;
    return base ? base->findField(fieldName) : -1;
}

const char *MqttPubcompDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_packetId
    };
    return (field >= 0 && field < 1) ? fieldTypeStrings[field] : nullptr;
}

const char **MqttPubcompDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *MqttPubcompDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int MqttPubcompDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    MqttPubcomp *pp = omnetpp::fromAnyPtr<MqttPubcomp>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void MqttPubcompDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPubcomp *pp = omnetpp::fromAnyPtr<MqttPubcomp>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'MqttPubcomp'", field);
    }
}

const char *MqttPubcompDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPubcomp *pp = omnetpp::fromAnyPtr<MqttPubcomp>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string MqttPubcompDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPubcomp *pp = omnetpp::fromAnyPtr<MqttPubcomp>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: return long2string(pp->getPacketId());
        default: return "";
    }
}

void MqttPubcompDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPubcomp *pp = omnetpp::fromAnyPtr<MqttPubcomp>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: pp->setPacketId(string2long(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPubcomp'", field);
    }
}

omnetpp::cValue MqttPubcompDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPubcomp *pp = omnetpp::fromAnyPtr<MqttPubcomp>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: return pp->getPacketId();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'MqttPubcomp' as cValue -- field index out of range?", field);
    }
}

void MqttPubcompDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPubcomp *pp = omnetpp::fromAnyPtr<MqttPubcomp>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: pp->setPacketId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPubcomp'", field);
    }
}

const char *MqttPubcompDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr MqttPubcompDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    MqttPubcomp *pp = omnetpp::fromAnyPtr<MqttPubcomp>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void MqttPubcompDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPubcomp *pp = omnetpp::fromAnyPtr<MqttPubcomp>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPubcomp'", field);
    }
}

Register_Class(MqttPingreq)

MqttPingreq::MqttPingreq(const char *name, short kind) : ::MqttMessage(name, kind)
{
}

MqttPingreq::MqttPingreq(const MqttPingreq& other) : ::MqttMessage(other)
{
    copy(other);
}

MqttPingreq::~MqttPingreq()
{
}

MqttPingreq& MqttPingreq::operator=(const MqttPingreq& other)
{
    if (this == &other) return *this;
    ::MqttMessage::operator=(other);
    copy(other);
    return *this;
}

void MqttPingreq::copy(const MqttPingreq& other)
{
}

void MqttPingreq::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::MqttMessage::parsimPack(b);
}

void MqttPingreq::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::MqttMessage::parsimUnpack(b);
}

class MqttPingreqDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
    };
  public:
    MqttPingreqDescriptor();
    virtual ~MqttPingreqDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(MqttPingreqDescriptor)

MqttPingreqDescriptor::MqttPingreqDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(MqttPingreq)), "MqttMessage")
{
    propertyNames = nullptr;
}

MqttPingreqDescriptor::~MqttPingreqDescriptor()
{
    delete[] propertyNames;
}

bool MqttPingreqDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<MqttPingreq *>(obj)!=nullptr;
}

const char **MqttPingreqDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *MqttPingreqDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int MqttPingreqDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 0+base->getFieldCount() : 0;
}

unsigned int MqttPingreqDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    return 0;
}

const char *MqttPingreqDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    return nullptr;
}

int MqttPingreqDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->findField(fieldName) : -1;
}

const char *MqttPingreqDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    return nullptr;
}

const char **MqttPingreqDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *MqttPingreqDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int MqttPingreqDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    MqttPingreq *pp = omnetpp::fromAnyPtr<MqttPingreq>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void MqttPingreqDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPingreq *pp = omnetpp::fromAnyPtr<MqttPingreq>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'MqttPingreq'", field);
    }
}

const char *MqttPingreqDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPingreq *pp = omnetpp::fromAnyPtr<MqttPingreq>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string MqttPingreqDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPingreq *pp = omnetpp::fromAnyPtr<MqttPingreq>(object); (void)pp;
    switch (field) {
        default: return "";
    }
}

void MqttPingreqDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPingreq *pp = omnetpp::fromAnyPtr<MqttPingreq>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPingreq'", field);
    }
}

omnetpp::cValue MqttPingreqDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPingreq *pp = omnetpp::fromAnyPtr<MqttPingreq>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'MqttPingreq' as cValue -- field index out of range?", field);
    }
}

void MqttPingreqDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPingreq *pp = omnetpp::fromAnyPtr<MqttPingreq>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPingreq'", field);
    }
}

const char *MqttPingreqDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    return nullptr;
}

omnetpp::any_ptr MqttPingreqDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    MqttPingreq *pp = omnetpp::fromAnyPtr<MqttPingreq>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void MqttPingreqDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPingreq *pp = omnetpp::fromAnyPtr<MqttPingreq>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPingreq'", field);
    }
}

Register_Class(MqttPingresp)

MqttPingresp::MqttPingresp(const char *name, short kind) : ::MqttMessage(name, kind)
{
}

MqttPingresp::MqttPingresp(const MqttPingresp& other) : ::MqttMessage(other)
{
    copy(other);
}

MqttPingresp::~MqttPingresp()
{
}

MqttPingresp& MqttPingresp::operator=(const MqttPingresp& other)
{
    if (this == &other) return *this;
    ::MqttMessage::operator=(other);
    copy(other);
    return *this;
}

void MqttPingresp::copy(const MqttPingresp& other)
{
}

void MqttPingresp::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::MqttMessage::parsimPack(b);
}

void MqttPingresp::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::MqttMessage::parsimUnpack(b);
}

class MqttPingrespDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
    };
  public:
    MqttPingrespDescriptor();
    virtual ~MqttPingrespDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(MqttPingrespDescriptor)

MqttPingrespDescriptor::MqttPingrespDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(MqttPingresp)), "MqttMessage")
{
    propertyNames = nullptr;
}

MqttPingrespDescriptor::~MqttPingrespDescriptor()
{
    delete[] propertyNames;
}

bool MqttPingrespDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<MqttPingresp *>(obj)!=nullptr;
}

const char **MqttPingrespDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *MqttPingrespDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int MqttPingrespDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 0+base->getFieldCount() : 0;
}

unsigned int MqttPingrespDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    return 0;
}

const char *MqttPingrespDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    return nullptr;
}

int MqttPingrespDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->findField(fieldName) : -1;
}

const char *MqttPingrespDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    return nullptr;
}

const char **MqttPingrespDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *MqttPingrespDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int MqttPingrespDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    MqttPingresp *pp = omnetpp::fromAnyPtr<MqttPingresp>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void MqttPingrespDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPingresp *pp = omnetpp::fromAnyPtr<MqttPingresp>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'MqttPingresp'", field);
    }
}

const char *MqttPingrespDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPingresp *pp = omnetpp::fromAnyPtr<MqttPingresp>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string MqttPingrespDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPingresp *pp = omnetpp::fromAnyPtr<MqttPingresp>(object); (void)pp;
    switch (field) {
        default: return "";
    }
}

void MqttPingrespDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPingresp *pp = omnetpp::fromAnyPtr<MqttPingresp>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPingresp'", field);
    }
}

omnetpp::cValue MqttPingrespDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    MqttPingresp *pp = omnetpp::fromAnyPtr<MqttPingresp>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'MqttPingresp' as cValue -- field index out of range?", field);
    }
}

void MqttPingrespDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPingresp *pp = omnetpp::fromAnyPtr<MqttPingresp>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPingresp'", field);
    }
}

const char *MqttPingrespDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    return nullptr;
}

omnetpp::any_ptr MqttPingrespDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    MqttPingresp *pp = omnetpp::fromAnyPtr<MqttPingresp>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void MqttPingrespDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttPingresp *pp = omnetpp::fromAnyPtr<MqttPingresp>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttPingresp'", field);
    }
}

Register_Class(MqttUnsubscribe)

MqttUnsubscribe::MqttUnsubscribe(const char *name, short kind) : ::MqttMessage(name, kind)
{
}

MqttUnsubscribe::MqttUnsubscribe(const MqttUnsubscribe& other) : ::MqttMessage(other)
{
    copy(other);
}

MqttUnsubscribe::~MqttUnsubscribe()
{
}

MqttUnsubscribe& MqttUnsubscribe::operator=(const MqttUnsubscribe& other)
{
    if (this == &other) return *this;
    ::MqttMessage::operator=(other);
    copy(other);
    return *this;
}

void MqttUnsubscribe::copy(const MqttUnsubscribe& other)
{
    this->packetId = other.packetId;
    this->topic = other.topic;
}

void MqttUnsubscribe::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::MqttMessage::parsimPack(b);
    doParsimPacking(b,this->packetId);
    doParsimPacking(b,this->topic);
}

void MqttUnsubscribe::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::MqttMessage::parsimUnpack(b);
    doParsimUnpacking(b,this->packetId);
    doParsimUnpacking(b,this->topic);
}

int MqttUnsubscribe::getPacketId() const
{
    return this->packetId;
}

void MqttUnsubscribe::setPacketId(int packetId)
{
    this->packetId = packetId;
}

const char * MqttUnsubscribe::getTopic() const
{
    return this->topic.c_str();
}

void MqttUnsubscribe::setTopic(const char * topic)
{
    this->topic = topic;
}

class MqttUnsubscribeDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_packetId,
        FIELD_topic,
    };
  public:
    MqttUnsubscribeDescriptor();
    virtual ~MqttUnsubscribeDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(MqttUnsubscribeDescriptor)

MqttUnsubscribeDescriptor::MqttUnsubscribeDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(MqttUnsubscribe)), "MqttMessage")
{
    propertyNames = nullptr;
}

MqttUnsubscribeDescriptor::~MqttUnsubscribeDescriptor()
{
    delete[] propertyNames;
}

bool MqttUnsubscribeDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<MqttUnsubscribe *>(obj)!=nullptr;
}

const char **MqttUnsubscribeDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *MqttUnsubscribeDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int MqttUnsubscribeDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 2+base->getFieldCount() : 2;
}

unsigned int MqttUnsubscribeDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_packetId
        FD_ISEDITABLE,    // FIELD_topic
    };
    return (field >= 0 && field < 2) ? fieldTypeFlags[field] : 0;
}

const char *MqttUnsubscribeDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "packetId",
        "topic",
    };
    return (field >= 0 && field < 2) ? fieldNames[field] : nullptr;
}

int MqttUnsubscribeDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "packetId") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "topic") == 0) return baseIndex + 1;
    return base ? base->findField(fieldName) : -1;
}

const char *MqttUnsubscribeDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_packetId
        "string",    // FIELD_topic
    };
    return (field >= 0 && field < 2) ? fieldTypeStrings[field] : nullptr;
}

const char **MqttUnsubscribeDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *MqttUnsubscribeDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int MqttUnsubscribeDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    MqttUnsubscribe *pp = omnetpp::fromAnyPtr<MqttUnsubscribe>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void MqttUnsubscribeDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttUnsubscribe *pp = omnetpp::fromAnyPtr<MqttUnsubscribe>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'MqttUnsubscribe'", field);
    }
}

const char *MqttUnsubscribeDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttUnsubscribe *pp = omnetpp::fromAnyPtr<MqttUnsubscribe>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string MqttUnsubscribeDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttUnsubscribe *pp = omnetpp::fromAnyPtr<MqttUnsubscribe>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: return long2string(pp->getPacketId());
        case FIELD_topic: return oppstring2string(pp->getTopic());
        default: return "";
    }
}

void MqttUnsubscribeDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttUnsubscribe *pp = omnetpp::fromAnyPtr<MqttUnsubscribe>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: pp->setPacketId(string2long(value)); break;
        case FIELD_topic: pp->setTopic((value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttUnsubscribe'", field);
    }
}

omnetpp::cValue MqttUnsubscribeDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    MqttUnsubscribe *pp = omnetpp::fromAnyPtr<MqttUnsubscribe>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: return pp->getPacketId();
        case FIELD_topic: return pp->getTopic();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'MqttUnsubscribe' as cValue -- field index out of range?", field);
    }
}

void MqttUnsubscribeDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttUnsubscribe *pp = omnetpp::fromAnyPtr<MqttUnsubscribe>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: pp->setPacketId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_topic: pp->setTopic(value.stringValue()); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttUnsubscribe'", field);
    }
}

const char *MqttUnsubscribeDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr MqttUnsubscribeDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    MqttUnsubscribe *pp = omnetpp::fromAnyPtr<MqttUnsubscribe>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void MqttUnsubscribeDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttUnsubscribe *pp = omnetpp::fromAnyPtr<MqttUnsubscribe>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttUnsubscribe'", field);
    }
}

Register_Class(MqttUnsuback)

MqttUnsuback::MqttUnsuback(const char *name, short kind) : ::MqttMessage(name, kind)
{
}

MqttUnsuback::MqttUnsuback(const MqttUnsuback& other) : ::MqttMessage(other)
{
    copy(other);
}

MqttUnsuback::~MqttUnsuback()
{
}

MqttUnsuback& MqttUnsuback::operator=(const MqttUnsuback& other)
{
    if (this == &other) return *this;
    ::MqttMessage::operator=(other);
    copy(other);
    return *this;
}

void MqttUnsuback::copy(const MqttUnsuback& other)
{
    this->packetId = other.packetId;
}

void MqttUnsuback::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::MqttMessage::parsimPack(b);
    doParsimPacking(b,this->packetId);
}

void MqttUnsuback::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::MqttMessage::parsimUnpack(b);
    doParsimUnpacking(b,this->packetId);
}

int MqttUnsuback::getPacketId() const
{
    return this->packetId;
}

void MqttUnsuback::setPacketId(int packetId)
{
    this->packetId = packetId;
}

class MqttUnsubackDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_packetId,
    };
  public:
    MqttUnsubackDescriptor();
    virtual ~MqttUnsubackDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(MqttUnsubackDescriptor)

MqttUnsubackDescriptor::MqttUnsubackDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(MqttUnsuback)), "MqttMessage")
{
    propertyNames = nullptr;
}

MqttUnsubackDescriptor::~MqttUnsubackDescriptor()
{
    delete[] propertyNames;
}

bool MqttUnsubackDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<MqttUnsuback *>(obj)!=nullptr;
}

const char **MqttUnsubackDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *MqttUnsubackDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int MqttUnsubackDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 1+base->getFieldCount() : 1;
}

unsigned int MqttUnsubackDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_packetId
    };
    return (field >= 0 && field < 1) ? fieldTypeFlags[field] : 0;
}

const char *MqttUnsubackDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "packetId",
    };
    return (field >= 0 && field < 1) ? fieldNames[field] : nullptr;
}

int MqttUnsubackDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "packetId") == 0) return baseIndex + 0;
    return base ? base->findField(fieldName) : -1;
}

const char *MqttUnsubackDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_packetId
    };
    return (field >= 0 && field < 1) ? fieldTypeStrings[field] : nullptr;
}

const char **MqttUnsubackDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *MqttUnsubackDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int MqttUnsubackDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    MqttUnsuback *pp = omnetpp::fromAnyPtr<MqttUnsuback>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void MqttUnsubackDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttUnsuback *pp = omnetpp::fromAnyPtr<MqttUnsuback>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'MqttUnsuback'", field);
    }
}

const char *MqttUnsubackDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttUnsuback *pp = omnetpp::fromAnyPtr<MqttUnsuback>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string MqttUnsubackDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttUnsuback *pp = omnetpp::fromAnyPtr<MqttUnsuback>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: return long2string(pp->getPacketId());
        default: return "";
    }
}

void MqttUnsubackDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttUnsuback *pp = omnetpp::fromAnyPtr<MqttUnsuback>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: pp->setPacketId(string2long(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttUnsuback'", field);
    }
}

omnetpp::cValue MqttUnsubackDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    MqttUnsuback *pp = omnetpp::fromAnyPtr<MqttUnsuback>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: return pp->getPacketId();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'MqttUnsuback' as cValue -- field index out of range?", field);
    }
}

void MqttUnsubackDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttUnsuback *pp = omnetpp::fromAnyPtr<MqttUnsuback>(object); (void)pp;
    switch (field) {
        case FIELD_packetId: pp->setPacketId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttUnsuback'", field);
    }
}

const char *MqttUnsubackDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr MqttUnsubackDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    MqttUnsuback *pp = omnetpp::fromAnyPtr<MqttUnsuback>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void MqttUnsubackDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttUnsuback *pp = omnetpp::fromAnyPtr<MqttUnsuback>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttUnsuback'", field);
    }
}

Register_Class(MqttDisconnect)

MqttDisconnect::MqttDisconnect(const char *name, short kind) : ::MqttMessage(name, kind)
{
}

MqttDisconnect::MqttDisconnect(const MqttDisconnect& other) : ::MqttMessage(other)
{
    copy(other);
}

MqttDisconnect::~MqttDisconnect()
{
}

MqttDisconnect& MqttDisconnect::operator=(const MqttDisconnect& other)
{
    if (this == &other) return *this;
    ::MqttMessage::operator=(other);
    copy(other);
    return *this;
}

void MqttDisconnect::copy(const MqttDisconnect& other)
{
}

void MqttDisconnect::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::MqttMessage::parsimPack(b);
}

void MqttDisconnect::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::MqttMessage::parsimUnpack(b);
}

class MqttDisconnectDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
    };
  public:
    MqttDisconnectDescriptor();
    virtual ~MqttDisconnectDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(MqttDisconnectDescriptor)

MqttDisconnectDescriptor::MqttDisconnectDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(MqttDisconnect)), "MqttMessage")
{
    propertyNames = nullptr;
}

MqttDisconnectDescriptor::~MqttDisconnectDescriptor()
{
    delete[] propertyNames;
}

bool MqttDisconnectDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<MqttDisconnect *>(obj)!=nullptr;
}

const char **MqttDisconnectDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *MqttDisconnectDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int MqttDisconnectDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 0+base->getFieldCount() : 0;
}

unsigned int MqttDisconnectDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    return 0;
}

const char *MqttDisconnectDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    return nullptr;
}

int MqttDisconnectDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->findField(fieldName) : -1;
}

const char *MqttDisconnectDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    return nullptr;
}

const char **MqttDisconnectDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *MqttDisconnectDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int MqttDisconnectDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    MqttDisconnect *pp = omnetpp::fromAnyPtr<MqttDisconnect>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void MqttDisconnectDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttDisconnect *pp = omnetpp::fromAnyPtr<MqttDisconnect>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'MqttDisconnect'", field);
    }
}

const char *MqttDisconnectDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttDisconnect *pp = omnetpp::fromAnyPtr<MqttDisconnect>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string MqttDisconnectDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    MqttDisconnect *pp = omnetpp::fromAnyPtr<MqttDisconnect>(object); (void)pp;
    switch (field) {
        default: return "";
    }
}

void MqttDisconnectDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttDisconnect *pp = omnetpp::fromAnyPtr<MqttDisconnect>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttDisconnect'", field);
    }
}

omnetpp::cValue MqttDisconnectDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    MqttDisconnect *pp = omnetpp::fromAnyPtr<MqttDisconnect>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'MqttDisconnect' as cValue -- field index out of range?", field);
    }
}

void MqttDisconnectDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttDisconnect *pp = omnetpp::fromAnyPtr<MqttDisconnect>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttDisconnect'", field);
    }
}

const char *MqttDisconnectDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    return nullptr;
}

omnetpp::any_ptr MqttDisconnectDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    MqttDisconnect *pp = omnetpp::fromAnyPtr<MqttDisconnect>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void MqttDisconnectDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    MqttDisconnect *pp = omnetpp::fromAnyPtr<MqttDisconnect>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MqttDisconnect'", field);
    }
}

namespace omnetpp {

}  // namespace omnetpp

