// src/api/api.js
import axios from "axios";

const api = axios.create({
  baseURL: "http://localhost:3000/api",
});

export const productAPI = {
  getAll: () => api.get("/products"),
  create: (data) => api.post("/products", data),
  update: (id, data) => api.put(`/products/${id}`, data),
  delete: (id) => api.delete(`/products/${id}`)
};