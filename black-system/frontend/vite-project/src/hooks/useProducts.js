// src/hooks/useProducts.js
import { useState, useEffect } from "react";
import { productAPI } from "../api/api";

export const useProducts = () => {
  const [products, setProducts] = useState([]);
  const [loading, setLoading] = useState(true);

  const fetchProducts = async () => {
    const res = await productAPI.getAll();
    setProducts(res.data);
    setLoading(false);
  };

  const addProduct = async (data) => {
    await productAPI.create(data);
    fetchProducts();
  };

  const updateProduct = async (id, data) => {
  const res = await productAPI.update(id, data);

  // 🔥 actualización optimizada (PRO)
  setProducts(prev =>
    prev.map(p => (p.id === id ? res.data : p))
  );
};

  const deleteProduct = async (id) => {
    await productAPI.delete(id);
    fetchProducts();
  };

  useEffect(() => {
    fetchProducts();
  }, []);

  return { products, loading, addProduct, updateProduct, deleteProduct };
};