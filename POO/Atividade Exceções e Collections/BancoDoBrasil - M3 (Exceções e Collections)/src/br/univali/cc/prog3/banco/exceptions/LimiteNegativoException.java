/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Exception.java to edit this template
 */
package br.univali.cc.prog3.banco.exceptions;

/**
 *
 * @author eduar
 */
public class LimiteNegativoException extends Exception {

    /**
     * Creates a new instance of <code>LimiteNegativoException</code> without
     * detail message.
     */
    public LimiteNegativoException() {
    }

    /**
     * Constructs an instance of <code>LimiteNegativoException</code> with the
     * specified detail message.
     *
     * @param msg the detail message.
     */
    public LimiteNegativoException(String msg) {
        super(msg);
    }
}
