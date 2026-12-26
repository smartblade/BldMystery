#pragma once

template<class T>
class B_Hash
{
public:
    B_Hash()
    {
        this->size = 0;
        this->deleteItems = true;
        this->lastItem = nullptr;
    }

    ~B_Hash()
    {
        this->lastItem = nullptr;
        for (int i = 0; i < 256; i++)
        {
            this->hash[i].Clear(this->deleteItems);
        }
        this->size = 0;
    }

    void Add(T *item)
    {
        int hashValue = HashValue(item->Id());
        hash[hashValue].Append(item);
        size++;
    }

    int Remove(const B_Name &key, int deleteItem)
    {
        unsigned int hashValue = HashValue(key);
        int index = hash[hashValue].FindItemIndex(key);
        if (index != -1)
        {
            size--;
            if (lastItem != nullptr && lastItem->Id() == key)
            {
                lastItem = nullptr;
            }
            hash[hashValue].Remove(index, deleteItem);
            return true;
        }
        return false;
    }

    T *Get(const char *key)
    {
        if (lastItem != nullptr && strcmp(lastItem->Id().String(), key) == 0)
        {
            return lastItem;
        }
        int hashValue = HashValue(key);
        int index = FindItemIndex(hash[hashValue], key);
        if (index != -1)
        {
            lastItem = hash[hashValue][index];
            return lastItem;
        }
        return nullptr;
    }

    T *Get(unsigned int index)
    {
        if (size <= index)
        {
            return nullptr;
        }
        unsigned int numItemsBefore = 0;
        unsigned int hashValue = 0;
        while ((numItemsBefore + hash[hashValue].size) <= index)
        {
            numItemsBefore += hash[hashValue].size;
            hashValue++;
        }
        return hash[hashValue][index - numItemsBefore];
    }

    int HashValue(const char *key)
    {
        int hashValue = 0;
        while (*key)
        {
            hashValue += *key;
            key++;
        }
        hashValue = hashValue & 0xFF;
        return hashValue;
    }

    unsigned int HashValue(const B_Name &key)
    {
        unsigned int hashValue = 0;
        int len = key.Length();
        const char *str = key.String();
        for (int i = 0; i < len; i++)
        {
            hashValue += str[i];
        }
        hashValue = hashValue & 0xFF;
        return hashValue;
    }

    int FindItemIndex(const B_Array<T> &items, const char *key)
    {
        for(unsigned int i = 0; i < items.size; i++)
        {
            if (strcmp(key, items.elements[i]->Id().String()) == 0)
            {
                return i;
            }
        }
        return -1;
    }

    unsigned int Size()
    {
        return size;
    }

    unsigned int size;
    B_DataBase<T> hash[256];
    int deleteItems;
    T *lastItem;
};
