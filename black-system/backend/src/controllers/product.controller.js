// src/controllers/product.controller.js
const productService = require("../services/product.service.js");

exports.getProducts = async (req, res, next) => {
  try {
    const data = await productService.getAll();
    res.json(data);
  } catch (error) {
    next(error);
  }
};

exports.createProduct = async (req, res, next) => {
  try {
    const data = await productService.create(req.body);
    res.status(201).json(data);
  } catch (error) {
    next(error);
  }
};

exports.updateProduct = async (req, res, next) => {
  try {
    const data = await productService.update(req.params.id, req.body);
    res.json(data);
  } catch (error) {
    next(error);
  }
};

exports.deleteProduct = async (req, res, next) => {
  try {
    await productService.delete(req.params.id);
    res.json({ message: "Eliminado" });
  } catch (error) {
    next(error);
  }
};