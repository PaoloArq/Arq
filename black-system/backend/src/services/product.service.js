// src/services/product.service.js
const supabase = require("../config/supabase");

class ProductService {
  async getAll() {
    const { data, error } = await supabase
      .from("products")
      .select("*");

    if (error) throw error;
    return data;
  }

  async create(product) {
    const { data, error } = await supabase
      .from("products")
      .insert([product])
      .select();

    if (error) throw error;
    return data[0];
  }

  async update(id, product) {
    const { data, error } = await supabase
      .from("products")
      .update(product)
      .eq("id", id)
      .select();

    if (error) throw error;
    return data[0];
  }

  async delete(id) {
    const { error } = await supabase
      .from("products")
      .delete()
      .eq("id", id);

    if (error) throw error;
    return true;
  }
}

module.exports = new ProductService();