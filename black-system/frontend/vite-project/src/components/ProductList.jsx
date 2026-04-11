// src/components/ProductList.jsx
export default function ProductList({ products, onDelete, onEdit }) {
  return (
    <div className="grid gap-4">
      {products.map(p => (
        <div key={p.id} className="p-4 border rounded shadow">
          <h2 className="font-bold">{p.nombre}</h2>
          <p>Precio: {p.precio}</p>
          <p>Stock: {p.stock}</p>
          <p>Categoría: {p.categoria}</p>

          <button onClick={() => onEdit(p)}>
            Editar
          </button>

          <button
            onClick={() => onDelete(p.id)}
            className="bg-red-500 text-white px-2 py-1 mt-2 rounded"
          >
            Eliminar
          </button>
        </div>
      ))}
    </div>
  );
}