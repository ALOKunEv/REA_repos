#nullable enable
using System;
using System.Collections.Generic;

public interface ICache<TKey, TValue> where TKey : notnull
{
    void Set(TKey key, TValue value);
    TValue Get(TKey key);
    void Remove(TKey key);
}

public class FifoCache<TKey, TValue> : ICache<TKey, TValue> where TKey : notnull
{
    private readonly int _capacity;
    private readonly Dictionary<TKey, TValue> _cache;
    private Queue<TKey> _queue;

    public FifoCache(int capacity)
    {
        if (capacity <= 0) throw new ArgumentException("Capacity must be > 0", nameof(capacity));
        _capacity = capacity;
        _cache = new Dictionary<TKey, TValue>(capacity);
        _queue = new Queue<TKey>(capacity);
    }

    public void Set(TKey key, TValue value)
    {
        if (_cache.ContainsKey(key))
        {
            _cache[key] = value;
            return;
        }

        if (_cache.Count >= _capacity)
        {
            var oldest = _queue.Dequeue();
            _cache.Remove(oldest);
        }

        _cache[key] = value;
        _queue.Enqueue(key);
    }

    public TValue Get(TKey key)
    {
        if (!_cache.TryGetValue(key, out var val))
            throw new KeyNotFoundException($"Key '{key}' not found in FIFO cache");
        return val;
    }

    public void Remove(TKey key)
    {
        if (!_cache.Remove(key)) return;

        var newQ = new Queue<TKey>(_queue.Count);
        foreach (var k in _queue)
        {
            if (!EqualityComparer<TKey>.Default.Equals(k, key))
                newQ.Enqueue(k);
        }
        _queue = newQ;
    }
}
public class LruCache<TKey, TValue> : ICache<TKey, TValue> where TKey : notnull
{
    private readonly int _capacity;
    private readonly Dictionary<TKey, LinkedListNode<(TKey Key, TValue Value)>> _cache;
    private readonly LinkedList<(TKey Key, TValue Value)> _usageOrder;

    public LruCache(int capacity)
    {
        if (capacity <= 0) throw new ArgumentException("Capacity must be > 0", nameof(capacity));
        _capacity = capacity;
        _cache = new Dictionary<TKey, LinkedListNode<(TKey, TValue)>>(capacity);
        _usageOrder = new LinkedList<(TKey, TValue)>();
    }

    public void Set(TKey key, TValue value)
    {
        if (_cache.TryGetValue(key, out var node) && node is not null)
        {
            node.Value = (key, value);
            _usageOrder.Remove(node);
            _usageOrder.AddFirst(node);
            return;
        }

        if (_cache.Count >= _capacity)
        {
          
            var lru = _usageOrder.Last;
            if (lru != null)
            {
                _cache.Remove(lru.Value.Key);
                _usageOrder.RemoveLast();
            }
        }

        var newNode = new LinkedListNode<(TKey, TValue)>((key, value));
        _usageOrder.AddFirst(newNode);
        _cache[key] = newNode;
    }

    public TValue Get(TKey key)
    {
        if (!_cache.TryGetValue(key, out var node) || node is null)
            throw new KeyNotFoundException($"Key '{key}' not found in LRU cache");

        _usageOrder.Remove(node);
        _usageOrder.AddFirst(node);
        return node.Value.Value;
    }

    public void Remove(TKey key)
    {
        if (_cache.TryGetValue(key, out var node) && node is not null)
        {
            _usageOrder.Remove(node);
            _cache.Remove(key);
        }
    }
}

class Program
{
    static void Main()
    {
        Console.WriteLine("FIFO Cache");
        ICache<string, int> fifo = new FifoCache<string, int>(3);
        fifo.Set("one", 1);
        fifo.Set("two", 2);
        fifo.Set("three", 3);
        Console.WriteLine(fifo.Get("one")); // 1

        fifo.Set("four", 4);
    }
}
