// src/components/ProductPage.jsx
import { useState } from "react";
import ProductList from "./ProductList";
import ProductForm from "./ProductForm";
import { useProducts } from "../hooks/useProducts";


export default function ProductPage() {
  const { products, loading, error, addProduct, updateProduct, deleteProduct } = useProducts();

   // 🔥 ESTADO PARA EDITAR
  const [selectedProduct, setSelectedProduct] = useState(null);

  // 🔹 cuando haces click en editar
  const handleEdit = (product) => {
    setSelectedProduct(product);
  };

   // 🔹 submit inteligente
  const handleSubmit = (form) => {
    if (selectedProduct) {
      updateProduct(selectedProduct.id, form);
      setSelectedProduct(null);
    } else {
      addProduct(form);
    }
  };

  if (loading) return <p>Cargando...</p>;
  if (error) return <p>Error: {error}</p>;

  return (
    <div className="max-w-xl mx-auto p-4">
      <h1 className="text-2xl font-bold mb-4">CRUD Productos</h1>

      <ProductForm onSubmit={handleSubmit} selectedProduct={selectedProduct} />

      <div className="mt-4">
        <ProductList products={products} onDelete={deleteProduct} onEdit={handleEdit} />
      </div>
    </div>
  );
}