// src/components/ProductForm.jsx
import { useState, useEffect } from "react";

export default function ProductForm({ onSubmit, selectedProduct }) {
  const [form, setForm] = useState({
    nombre: "",
    precio: "",
    stock: "",
    categoria: ""
  });

  // 🔥 CARGAR DATOS AL EDITAR
  useEffect(() => {
    if (selectedProduct) {
      setForm(selectedProduct);
    }
  }, [selectedProduct]);


  const handleChange = (e) => {
    setForm({ ...form, [e.target.name]: e.target.value });
  };

  const handleSubmit = (e) => {
    e.preventDefault();
    onSubmit(form);
  };

  return (
    <form onSubmit={handleSubmit} className="space-y-2">
      <input name="nombre" placeholder="Nombre" onChange={handleChange} className="border p-2 w-full"/>
      <input name="precio" placeholder="Precio" onChange={handleChange} className="border p-2 w-full"/>
      <input name="stock" placeholder="Stock" onChange={handleChange} className="border p-2 w-full"/>
      <input name="categoria" placeholder="Categoría" onChange={handleChange} className="border p-2 w-full"/>

      <button>
        {selectedProduct ? "Actualizar" : "Crear"}
      </button>
    </form>
  );
}